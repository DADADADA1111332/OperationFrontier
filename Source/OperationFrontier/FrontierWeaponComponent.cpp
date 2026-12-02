#include "FrontierWeaponComponent.h"

#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "FrontierHealthComponent.h"
#include "FrontierEquipmentCatalog.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

UFrontierWeaponComponent::UFrontierWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UFrontierWeaponComponent::BeginPlay()
{
    Super::BeginPlay();
    EquipWeaponById(CurrentWeaponId);
    SetAmmoType(CurrentAmmoId);
}

bool UFrontierWeaponComponent::EquipWeaponById(FName WeaponId)
{
    FFrontierWeaponDefinition Definition;
    if (!UFrontierEquipmentCatalog::FindWeapon(WeaponId, Definition)) return false;
    StopFire();
    if (UWorld* World = GetWorld()) World->GetTimerManager().ClearTimer(ReloadTimerHandle);
    bIsReloading = false;
    CurrentWeaponId = Definition.Id;
    CurrentCaliber = Definition.Caliber;
    Damage = Definition.Damage;
    RoundsPerMinute = Definition.RoundsPerMinute;
    MagazineCapacity = FMath::Max(1, Definition.MagazineCapacity);
    ReloadDuration = FMath::Max(0.1f, Definition.ReloadDuration);
    Range = FMath::Max(1.0f, Definition.Range);
    ArmorPenetration = Definition.ArmorPenetration;
    AmmoTier = FMath::Clamp(Definition.ArmorPenetration, 1, 6);
    MagazineAmmo = MagazineCapacity;
    ReserveAmmo = FMath::Max(ReserveAmmo, MagazineCapacity);
    AttachmentDamageMultiplier = 1.0f;
    CurrentAmmoId = NAME_None;
    AmmoDamageMultiplier = 1.0f;
    for (const FFrontierAmmoDefinition& Ammo : UFrontierEquipmentCatalog::GetAmmo())
    {
        if (Ammo.Caliber == CurrentCaliber)
        {
            SetAmmoType(Ammo.Id);
            break;
        }
    }
    return true;
}

bool UFrontierWeaponComponent::SetAmmoType(FName AmmoId)
{
    for (const FFrontierAmmoDefinition& Ammo : UFrontierEquipmentCatalog::GetAmmo())
    {
        if (Ammo.Id == AmmoId && Ammo.Caliber == CurrentCaliber)
        {
            CurrentAmmoId = Ammo.Id;
            ArmorPenetration = Ammo.ArmorPenetration;
            AmmoTier = FMath::Clamp(Ammo.ArmorPenetration, 1, 6);
            AmmoDamageMultiplier = Ammo.DamageMultiplier;
            return true;
        }
    }
    return false;
}

bool UFrontierWeaponComponent::InstallAttachment(FName AttachmentId)
{
    for (const FFrontierAttachmentDefinition& Attachment : UFrontierEquipmentCatalog::GetAttachments())
    {
        if (Attachment.Id == AttachmentId && (Attachment.CompatibleWeaponClass == FName(TEXT("Any")) || Attachment.CompatibleWeaponClass == CurrentWeaponId))
        {
            AttachmentDamageMultiplier = Attachment.DamageMultiplier;
            return true;
        }
    }
    return false;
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

    // Movement-friendly accuracy: walking remains highly accurate without a stop-to-fire penalty.
    // Sprinting and being airborne add a modest, controllable spread rather than disabling accurate fire.
    float SpreadDegrees = 0.12f;
    if (OwnerCharacter->GetCharacterMovement())
    {
        const UCharacterMovementComponent* Movement = OwnerCharacter->GetCharacterMovement();
        const float Speed2D = OwnerCharacter->GetVelocity().Size2D();
        if (Movement->IsFalling())
        {
            SpreadDegrees = 0.90f;
        }
        else if (OwnerCharacter->bIsCrouched)
        {
            SpreadDegrees = 0.06f;
        }
        else if (Speed2D > Movement->MaxWalkSpeed * 1.15f)
        {
            SpreadDegrees = 0.55f;
        }
        else if (Speed2D > 15.0f)
        {
            SpreadDegrees = 0.18f;
        }
    }

    if (UFrontierHealthComponent* OwnHealth = OwnerCharacter->FindComponentByClass<UFrontierHealthComponent>())
    {
        // Arm injuries make weapon control progressively less stable, up to +1.5 degrees.
        SpreadDegrees += OwnHealth->GetAimPenalty() * 1.5f;
    }

    const FVector ShotDirection = FMath::VRandCone(
        Camera->GetForwardVector(),
        FMath::DegreesToRadians(SpreadDegrees));
    const FVector End = Start + ShotDirection * Range;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierWeaponTrace), true, OwnerCharacter);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            if (UFrontierHealthComponent* Health = HitActor->FindComponentByClass<UFrontierHealthComponent>())
            {
                const bool bHeadshot = Hit.BoneName.ToString().Contains(TEXT("head"), ESearchCase::IgnoreCase);
                Health->ApplyBallisticDamage(Damage * AmmoDamageMultiplier * AttachmentDamageMultiplier, ArmorPenetration, bHeadshot, Hit.BoneName);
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
