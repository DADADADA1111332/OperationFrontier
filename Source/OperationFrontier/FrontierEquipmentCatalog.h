#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FrontierEquipmentCatalog.generated.h"

UENUM(BlueprintType)
enum class EFrontierWeaponClass : uint8
{
    AssaultRifle, SMG, MarksmanRifle, SniperRifle, Shotgun, LMG, Pistol
};

UENUM(BlueprintType)
enum class EFrontierArmorSlot : uint8
{
    Helmet, Vest
};

UENUM(BlueprintType)
enum class EFrontierGearSlot : uint8
{
    Backpack, ChestRig, Headset, Tactical
};

USTRUCT(BlueprintType)
struct FFrontierWeaponDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Id = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EFrontierWeaponClass WeaponClass = EFrontierWeaponClass::AssaultRifle;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Caliber = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.1")) float Damage = 30.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1.0")) float RoundsPerMinute = 600.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1")) int32 MagazineCapacity = 30;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.1")) float ReloadDuration = 2.2f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1.0")) float Range = 10000.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0", ClampMax="6")) int32 ArmorPenetration = 2;
};

USTRUCT(BlueprintType)
struct FFrontierArmorDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Id = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EFrontierArmorSlot Slot = EFrontierArmorSlot::Vest;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1", ClampMax="6")) int32 ArmorClass = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1")) float MaxDurability = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0", ClampMax="0.9")) float BaseDamageReduction = 0.25f;
};

USTRUCT(BlueprintType)
struct FFrontierAttachmentDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Id = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName CompatibleWeaponClass = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float DamageMultiplier = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float RecoilMultiplier = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float AimSpreadMultiplier = 1.0f;
};

USTRUCT(BlueprintType)
struct FFrontierAmmoDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Id = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Caliber = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0", ClampMax="6")) int32 ArmorPenetration = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="1", ClampMax="6")) int32 AmmoTier = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.1")) float DamageMultiplier = 1.0f;
};

UCLASS()
class OPERATIONFRONTIER_API UFrontierEquipmentCatalog : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="Frontier|Catalog")
    static TArray<FFrontierWeaponDefinition> GetWeapons();

    UFUNCTION(BlueprintCallable, Category="Frontier|Catalog")
    static bool FindWeapon(FName Id, FFrontierWeaponDefinition& OutDefinition);

    UFUNCTION(BlueprintPure, Category="Frontier|Catalog")
    static TArray<FFrontierArmorDefinition> GetArmor();

    UFUNCTION(BlueprintCallable, Category="Frontier|Catalog")
    static bool FindArmor(FName Id, FFrontierArmorDefinition& OutDefinition);

    UFUNCTION(BlueprintPure, Category="Frontier|Catalog")
    static TArray<FFrontierAttachmentDefinition> GetAttachments();

    UFUNCTION(BlueprintPure, Category="Frontier|Catalog")
    static TArray<FFrontierAmmoDefinition> GetAmmo();
};
