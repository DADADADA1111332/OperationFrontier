#include "FrontierEquipmentComponent.h"
#include "FrontierInventoryComponent.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UFrontierEquipmentComponent::UFrontierEquipmentComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UFrontierEquipmentComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UFrontierEquipmentComponent, Helmet);
    DOREPLIFETIME(UFrontierEquipmentComponent, Vest);
    DOREPLIFETIME(UFrontierEquipmentComponent, BackpackId);
    DOREPLIFETIME(UFrontierEquipmentComponent, ChestRigId);
    DOREPLIFETIME(UFrontierEquipmentComponent, HeadsetId);
    DOREPLIFETIME(UFrontierEquipmentComponent, TacticalId);
    DOREPLIFETIME(UFrontierEquipmentComponent, InventoryBonusSlots);
}

bool UFrontierEquipmentComponent::EquipArmor(FName ArmorId)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    FFrontierArmorDefinition Definition;
    if (!UFrontierEquipmentCatalog::FindArmor(ArmorId, Definition))
    {
        return false;
    }

    FFrontierArmorState& State = Definition.Slot == EFrontierArmorSlot::Helmet ? Helmet : Vest;
    State.ItemId = Definition.Id;
    State.MaximumDurability = FMath::Max(1.0f, Definition.MaxDurability);
    State.CurrentDurability = State.MaximumDurability;
    return true;
}

bool UFrontierEquipmentComponent::EquipGear(EFrontierGearSlot Slot, FName GearId)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    if (GearId.IsNone())
    {
        return false;
    }

    switch (Slot)
    {
    case EFrontierGearSlot::Backpack:
        if (GearId == FName(TEXT("BAG_SCOUT"))) InventoryBonusSlots = 6;
        else if (GearId == FName(TEXT("BAG_FIELD"))) InventoryBonusSlots = 12;
        else if (GearId == FName(TEXT("BAG_ASSAULT"))) InventoryBonusSlots = 18;
        else if (GearId == FName(TEXT("BAG_EXPEDITION"))) InventoryBonusSlots = 24;
        else return false;
        BackpackId = GearId;
        if (AActor* OwnerActor = GetOwner())
        {
            if (UFrontierInventoryComponent* Inventory = OwnerActor->FindComponentByClass<UFrontierInventoryComponent>())
            {
                Inventory->SetBonusCapacity(InventoryBonusSlots);
            }
        }
        return true;
    case EFrontierGearSlot::ChestRig:
        if (GearId != FName(TEXT("RIG_LIGHT")) && GearId != FName(TEXT("RIG_TACTICAL")) && GearId != FName(TEXT("RIG_HEAVY"))) return false;
        ChestRigId = GearId;
        return true;
    case EFrontierGearSlot::Headset:
        if (GearId != FName(TEXT("HEADSET_COMMS")) && GearId != FName(TEXT("HEADSET_RECON"))) return false;
        HeadsetId = GearId;
        return true;
    case EFrontierGearSlot::Tactical:
        if (GearId != FName(TEXT("TACTICAL_MEDKIT")) && GearId != FName(TEXT("TACTICAL_SMOKE")) && GearId != FName(TEXT("TACTICAL_FRAG"))) return false;
        TacticalId = GearId;
        return true;
    default:
        return false;
    }
}

FName UFrontierEquipmentComponent::GetEquippedGear(EFrontierGearSlot Slot) const
{
    switch (Slot)
    {
    case EFrontierGearSlot::Backpack: return BackpackId;
    case EFrontierGearSlot::ChestRig: return ChestRigId;
    case EFrontierGearSlot::Headset: return HeadsetId;
    case EFrontierGearSlot::Tactical: return TacticalId;
    default: return NAME_None;
    }
}

float UFrontierEquipmentComponent::RepairArmor(bool bHelmet, float RepairAmount)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return 0.0f;
    if (RepairAmount <= 0.0f) return 0.0f;
    FFrontierArmorState& State = bHelmet ? Helmet : Vest;
    if (State.ItemId.IsNone() || State.MaximumDurability <= 0.0f) return 0.0f;
    const float Previous = State.CurrentDurability;
    State.CurrentDurability = FMath::Clamp(State.CurrentDurability + RepairAmount, 0.0f, State.MaximumDurability);
    return State.CurrentDurability - Previous;
}

float UFrontierEquipmentComponent::ApplyArmorMitigation(float IncomingDamage, int32 ArmorPenetration, bool bHeadshot)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return IncomingDamage;
    if (IncomingDamage <= 0.0f)
    {
        return 0.0f;
    }

    FFrontierArmorState& State = bHeadshot ? Helmet : Vest;
    if (State.ItemId.IsNone() || State.CurrentDurability <= 0.0f)
    {
        return IncomingDamage;
    }

    FFrontierArmorDefinition Definition;
    if (!UFrontierEquipmentCatalog::FindArmor(State.ItemId, Definition))
    {
        State = FFrontierArmorState();
        return IncomingDamage;
    }

    const int32 Penetration = FMath::Clamp(ArmorPenetration, 0, 6);
    const int32 ClassGap = Definition.ArmorClass - Penetration;
    float Reduction = Definition.BaseDamageReduction;
    if (ClassGap > 0)
    {
        Reduction = FMath::Clamp(Definition.BaseDamageReduction + 0.08f * ClassGap, 0.0f, 0.80f);
    }
    else if (ClassGap < 0)
    {
        Reduction *= 0.35f;
    }

    const float BlockedDamage = IncomingDamage * Reduction;
    State.CurrentDurability = FMath::Max(0.0f, State.CurrentDurability - (IncomingDamage * 0.35f));
    if (State.CurrentDurability <= 0.0f)
    {
        State.ItemId = NAME_None;
    }
    return FMath::Max(0.0f, IncomingDamage - BlockedDamage);
}
