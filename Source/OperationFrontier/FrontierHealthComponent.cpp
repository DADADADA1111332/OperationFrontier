#include "FrontierHealthComponent.h"
#include "FrontierEquipmentComponent.h"
#include "Net/UnrealNetwork.h"

UFrontierHealthComponent::UFrontierHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    SetIsReplicatedByDefault(true);
}

void UFrontierHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UFrontierHealthComponent, CurrentHealth);
    DOREPLIFETIME(UFrontierHealthComponent, BodyInjuries);
    DOREPLIFETIME(UFrontierHealthComponent, bAnyBleeding);
}

void UFrontierHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    BodyInjuries.SetNum(static_cast<int32>(EFrontierBodyPart::RightLeg) + 1);
}

void UFrontierHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if ((GetOwner() && !GetOwner()->HasAuthority()) || !IsAlive() || !bAnyBleeding) return;
    BleedTickAccumulator += DeltaTime;
    if (BleedTickAccumulator >= 1.0f)
    {
        BleedTickAccumulator = 0.0f;
        ApplyDamage(1.5f);
    }
}

FFrontierBodyInjury& UFrontierHealthComponent::GetInjuryRef(EFrontierBodyPart Part)
{
    const int32 Index = static_cast<int32>(Part);
    if (!BodyInjuries.IsValidIndex(Index)) BodyInjuries.SetNum(Index + 1);
    return BodyInjuries[Index];
}

const FFrontierBodyInjury& UFrontierHealthComponent::GetInjury(EFrontierBodyPart Part) const
{
    static const FFrontierBodyInjury Empty;
    const int32 Index = static_cast<int32>(Part);
    return BodyInjuries.IsValidIndex(Index) ? BodyInjuries[Index] : Empty;
}
float UFrontierHealthComponent::GetInjurySeverity(EFrontierBodyPart Part) const { return GetInjury(Part).Severity; }
float UFrontierHealthComponent::GetMovementPenalty() const
{
    const float LegSeverity = FMath::Max(GetInjurySeverity(EFrontierBodyPart::LeftLeg), GetInjurySeverity(EFrontierBodyPart::RightLeg));
    return FMath::Clamp(LegSeverity / 200.0f, 0.0f, 0.45f);
}

float UFrontierHealthComponent::GetAimPenalty() const
{
    const float ArmSeverity = FMath::Max(GetInjurySeverity(EFrontierBodyPart::LeftArm), GetInjurySeverity(EFrontierBodyPart::RightArm));
    return FMath::Clamp(ArmSeverity / 100.0f, 0.0f, 1.0f);
}
void UFrontierHealthComponent::AddInjury(EFrontierBodyPart Part, float Damage, bool bHeadshot)
{
    FFrontierBodyInjury& Injury = GetInjuryRef(Part);
    Injury.Severity = FMath::Clamp(Injury.Severity + Damage * (bHeadshot ? 1.1f : 0.65f), 0.0f, 100.0f);
    if (Injury.Severity >= 25.0f) Injury.bBleeding = true;
    bAnyBleeding |= Injury.bBleeding;
}
bool UFrontierHealthComponent::TreatWithBandage()
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    bool bChanged = false;
    for (FFrontierBodyInjury& Injury : BodyInjuries) { if (Injury.bBleeding) bChanged = true; Injury.bBleeding = false; }
    bAnyBleeding = false;
    return bChanged;
}
bool UFrontierHealthComponent::TreatWithSplint()
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    bool bChanged = false;
    const EFrontierBodyPart Parts[] = { EFrontierBodyPart::LeftArm, EFrontierBodyPart::RightArm, EFrontierBodyPart::LeftLeg, EFrontierBodyPart::RightLeg };
    for (EFrontierBodyPart Part : Parts)
    {
        FFrontierBodyInjury& Injury = GetInjuryRef(Part);
        if (Injury.Severity > 0.0f) { Injury.Severity = FMath::Max(0.0f, Injury.Severity - 45.0f); bChanged = true; }
    }
    return bChanged;
}
bool UFrontierHealthComponent::TreatWithSurgeryKit()
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    bool bChanged = false;
    for (FFrontierBodyInjury& Injury : BodyInjuries)
    {
        if (Injury.Severity > 0.0f || Injury.bBleeding) bChanged = true;
        Injury.Severity = FMath::Max(0.0f, Injury.Severity - 70.0f);
        Injury.bBleeding = false;
    }
    bAnyBleeding = false;
    return bChanged;
}

float UFrontierHealthComponent::ApplyDamage(float DamageAmount)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return 0.0f;
    if (DamageAmount <= 0.0f || !IsAlive())
    {
        return 0.0f;
    }

    const float PreviousHealth = CurrentHealth;
    CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaximumHealth);
    const float AppliedDamage = PreviousHealth - CurrentHealth;

    if (AppliedDamage > 0.0f)
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaximumHealth);
    }

    if (CurrentHealth <= 0.0f && !bDeathEventSent)
    {
        bDeathEventSent = true;
        OnDeath.Broadcast();
    }

    return AppliedDamage;
}

float UFrontierHealthComponent::ApplyBallisticDamage(float DamageAmount, int32 ArmorPenetration, bool bHeadshot, FName HitBone)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return 0.0f;
    if (DamageAmount <= 0.0f || !IsAlive())
    {
        return 0.0f;
    }
    float FinalDamage = DamageAmount;
    if (AActor* OwnerActor = GetOwner())
    {
        if (UFrontierEquipmentComponent* Equipment = OwnerActor->FindComponentByClass<UFrontierEquipmentComponent>())
        {
            FinalDamage = Equipment->ApplyArmorMitigation(DamageAmount, ArmorPenetration, bHeadshot);
        }
    }
    const FString Bone = HitBone.ToString().ToLower();
    EFrontierBodyPart Part = EFrontierBodyPart::Torso;
    if (Bone.Contains(TEXT("head")) || bHeadshot) Part = EFrontierBodyPart::Head;
    else if (Bone.Contains(TEXT("arm_l")) || Bone.Contains(TEXT("hand_l")) || Bone.Contains(TEXT("upperarm_l")) || Bone.Contains(TEXT("lowerarm_l"))) Part = EFrontierBodyPart::LeftArm;
    else if (Bone.Contains(TEXT("arm_r")) || Bone.Contains(TEXT("hand_r")) || Bone.Contains(TEXT("upperarm_r")) || Bone.Contains(TEXT("lowerarm_r"))) Part = EFrontierBodyPart::RightArm;
    else if (Bone.Contains(TEXT("leg_l")) || Bone.Contains(TEXT("foot_l")) || Bone.Contains(TEXT("thigh_l")) || Bone.Contains(TEXT("calf_l"))) Part = EFrontierBodyPart::LeftLeg;
    else if (Bone.Contains(TEXT("leg_r")) || Bone.Contains(TEXT("foot_r")) || Bone.Contains(TEXT("thigh_r")) || Bone.Contains(TEXT("calf_r"))) Part = EFrontierBodyPart::RightLeg;
    AddInjury(Part, FinalDamage, bHeadshot);
    return ApplyDamage(FinalDamage);
}

float UFrontierHealthComponent::Heal(float HealAmount)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return 0.0f;
    if (HealAmount <= 0.0f || !IsAlive())
    {
        return 0.0f;
    }

    const float PreviousHealth = CurrentHealth;
    CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaximumHealth);
    const float RestoredHealth = CurrentHealth - PreviousHealth;

    if (RestoredHealth > 0.0f)
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaximumHealth);
    }

    return RestoredHealth;
}
