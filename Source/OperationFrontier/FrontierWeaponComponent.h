#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FrontierEquipmentCatalog.h"
#include "FrontierWeaponComponent.generated.h"

UCLASS(ClassGroup=(Frontier), meta=(BlueprintSpawnableComponent))
class OPERATIONFRONTIER_API UFrontierWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFrontierWeaponComponent();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StartFire();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StopFire();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void Reload();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool EquipWeaponById(FName WeaponId);

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool SetAmmoType(FName AmmoId);

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool InstallAttachment(FName AttachmentId);

    UFUNCTION(BlueprintPure, Category="Weapon")
    FName GetCurrentWeaponId() const { return CurrentWeaponId; }

    UFUNCTION(BlueprintPure, Category="Weapon")
    FName GetCurrentAmmoId() const { return CurrentAmmoId; }

    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetMagazineAmmo() const { return MagazineAmmo; }

    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetAmmoPenetration() const { return ArmorPenetration; }

    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetAmmoTier() const { return AmmoTier; }

    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetReserveAmmo() const { return ReserveAmmo; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin="0.1"))
    float Damage = 32.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin="1.0"))
    float RoundsPerMinute = 600.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin="1.0"))
    float Range = 10000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin="0.1"))
    float ReloadDuration = 2.2f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin="1"))
    int32 MagazineCapacity = 30;

    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Weapon")
    int32 MagazineAmmo = 30;

    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Weapon")
    int32 ReserveAmmo = 120;

private:
    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    void FireShot();
    void FinishReload();

    UFUNCTION(Server, Reliable)
    void ServerStartFire();

    UFUNCTION(Server, Reliable)
    void ServerStopFire();

    UFUNCTION(Server, Reliable)
    void ServerReload();

    UPROPERTY(Replicated)
    FName CurrentWeaponId = FName(TEXT("AR_RANGER"));

    UPROPERTY(Replicated)
    FName CurrentAmmoId = FName(TEXT("AMMO_556_BALL"));

    FName CurrentCaliber = FName(TEXT("5.56x45"));
    int32 ArmorPenetration = 2;
    int32 AmmoTier = 2;
    float AmmoDamageMultiplier = 1.0f;
    float AttachmentDamageMultiplier = 1.0f;
    FTimerHandle FireTimerHandle;
    FTimerHandle ReloadTimerHandle;
    bool bWantsToFire = false;
    bool bIsReloading = false;
};
