#include "FrontierWeaponComponent.h"

#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "FrontierHealthComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

UFrontierWeaponComponent::UFrontierWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UFrontierWeaponComponent::StartFire()
{
    if (bWantsToFire)
    {
        return;
    }

    bWantsToFire = true;
    if (!bIsReloading)
    {
        FireShot();
    }
}

void UFrontierWeaponComponent::StopFire()
{
    bWantsToFire = false;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FireTimerHandle);
    }
}

void UFrontierWeaponComponent::FireShot()
{
    if (!bWantsToFire || bIsReloading || MagazineAmmo <= 0)
    {
        if (MagazineAmmo <= 0)
        {
            Reload();
        }
        return;
    }

    ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
    if (!OwnerCharacter)
    {
        StopFire();
        return;
    }

    UCameraComponent* Camera = OwnerCharacter->FindComponentByClass<UCameraComponent>();
    if (!Camera)
    {
        StopFire();
        return;
    }

    --MagazineAmmo;

    const FVector Start = Camera->GetComponentLocation();
    const FVector End = Start + Camera->GetForwardVector() * Range;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierWeaponTrace), true, OwnerCharacter);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            if (UFrontierHealthComponent* Health = HitActor->FindComponentByClass<UFrontierHealthComponent>())
            {
                Health->ApplyDamage(Damage);
            }
        }
    }

    const float FireInterval = 60.0f / FMath::Max(1.0f, RoundsPerMinute);
    if (bWantsToFire && MagazineAmmo > 0)
    {
        GetWorld()->GetTimerManager().SetTimer(FireTimerHandle, this, &UFrontierWeaponComponent::FireShot, FireInterval, false);
    }
    else if (MagazineAmmo <= 0)
    {
        Reload();
    }
}

void UFrontierWeaponComponent::Reload()
{
    if (bIsReloading || MagazineAmmo >= MagazineCapacity || ReserveAmmo <= 0)
    {
        return;
    }

    bIsReloading = true;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FireTimerHandle);
        World->GetTimerManager().SetTimer(ReloadTimerHandle, this, &UFrontierWeaponComponent::FinishReload, ReloadDuration, false);
    }
}

void UFrontierWeaponComponent::FinishReload()
{
    const int32 Needed = MagazineCapacity - MagazineAmmo;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    MagazineAmmo += Loaded;
    ReserveAmmo -= Loaded;
    bIsReloading = false;

    if (bWantsToFire)
    {
        FireShot();
    }
}
