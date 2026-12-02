#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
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

    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetMagazineAmmo() const { return MagazineAmmo; }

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

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Weapon")
    int32 MagazineAmmo = 30;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Weapon")
    int32 ReserveAmmo = 120;

private:
    void FireShot();
    void FinishReload();

    FTimerHandle FireTimerHandle;
    FTimerHandle ReloadTimerHandle;
    bool bWantsToFire = false;
    bool bIsReloading = false;
};
