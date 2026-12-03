#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FrontierEquipmentCatalog.h"
#include "FrontierEquipmentComponent.generated.h"

USTRUCT(BlueprintType)
struct FFrontierArmorState
{
    GENERATED_BODY()
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FName ItemId = NAME_None;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float CurrentDurability = 0.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MaximumDurability = 0.0f;
};

UCLASS(ClassGroup=(Frontier), meta=(BlueprintSpawnableComponent))
class OPERATIONFRONTIER_API UFrontierEquipmentComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UFrontierEquipmentComponent();

    UFUNCTION(BlueprintCallable, Category="Equipment")
    bool EquipArmor(FName ArmorId);

    UFUNCTION(BlueprintCallable, Category="Equipment")
    bool EquipGear(EFrontierGearSlot Slot, FName GearId);

    UFUNCTION(BlueprintPure, Category="Equipment")
    FFrontierArmorState GetHelmet() const { return Helmet; }

    UFUNCTION(BlueprintPure, Category="Equipment")
    FFrontierArmorState GetVest() const { return Vest; }

    UFUNCTION(BlueprintPure, Category="Equipment")
    int32 GetInventoryBonusSlots() const { return InventoryBonusSlots; }

    UFUNCTION(BlueprintPure, Category="Equipment")
    FName GetEquippedGear(EFrontierGearSlot Slot) const;

    UFUNCTION(BlueprintCallable, Category="Equipment")
    float RepairArmor(bool bHelmet, float RepairAmount);

    UFUNCTION(BlueprintCallable, Category="Equipment")
    float ApplyArmorMitigation(float IncomingDamage, int32 ArmorPenetration, bool bHeadshot);

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FFrontierArmorState Helmet;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FFrontierArmorState Vest;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FName BackpackId = NAME_None;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FName ChestRigId = NAME_None;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FName HeadsetId = NAME_None;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    FName TacticalId = NAME_None;
    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Equipment", meta=(AllowPrivateAccess="true"))
    int32 InventoryBonusSlots = 0;
};
