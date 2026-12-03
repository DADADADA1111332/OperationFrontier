#include "FrontierCharacter.h"
#include "Net/UnrealNetwork.h"
#include "FrontierHealthComponent.h"
#include "FrontierInventoryComponent.h"
#include "FrontierWeaponComponent.h"
#include "FrontierEquipmentComponent.h"
#include "FrontierGameUserSettings.h"
#include "FrontierLootContainer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"

AFrontierCharacter::AFrontierCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    HealthComponent = CreateDefaultSubobject<UFrontierHealthComponent>(TEXT("HealthComponent"));
    InventoryComponent = CreateDefaultSubobject<UFrontierInventoryComponent>(TEXT("InventoryComponent"));
    WeaponComponent = CreateDefaultSubobject<UFrontierWeaponComponent>(TEXT("WeaponComponent"));
    EquipmentComponent = CreateDefaultSubobject<UFrontierEquipmentComponent>(TEXT("EquipmentComponent"));

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
}

void AFrontierCharacter::BeginPlay()
{
    Super::BeginPlay();
    Stamina = MaximumStamina;
    if (HealthComponent)
    {
        HealthComponent->OnDeath.AddDynamic(this, &AFrontierCharacter::HandlePlayerDeath);
    }
    if (HasAuthority() && EquipmentComponent)
    {
        EquipmentComponent->EquipArmor(FName(TEXT("HELMET_PATROL")));
        EquipmentComponent->EquipArmor(FName(TEXT("VEST_TACTICAL")));
        EquipmentComponent->EquipGear(EFrontierGearSlot::Backpack, FName(TEXT("BAG_SCOUT")));
    }
    if (HasAuthority() && InventoryComponent)
    {
        InventoryComponent->AddItem(FName(TEXT("MEDKIT")), 2, 3);
        InventoryComponent->AddItem(FName(TEXT("ARMOR_REPAIR_KIT")), 1, 2);
        InventoryComponent->AddItem(FName(TEXT("HELMET_REPAIR_KIT")), 1, 2);
        InventoryComponent->AddItem(FName(TEXT("BANDAGE")), 2, 5);
        InventoryComponent->AddItem(FName(TEXT("SPLINT")), 1, 3);
        InventoryComponent->AddItem(FName(TEXT("SURGERY_KIT")), 1, 2);
    }
}

void AFrontierCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateMovementState(DeltaSeconds);
}

void AFrontierCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AFrontierCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AFrontierCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AFrontierCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AFrontierCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AFrontierCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AFrontierCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Pressed, this, &AFrontierCharacter::HandleCrouchPressed);
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Released, this, &AFrontierCharacter::HandleCrouchReleased);
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, WeaponComponent.Get(), &UFrontierWeaponComponent::StartFire);
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Released, WeaponComponent.Get(), &UFrontierWeaponComponent::StopFire);
    PlayerInputComponent->BindAction(TEXT("Reload"), IE_Pressed, this, &AFrontierCharacter::HandleReload);
    PlayerInputComponent->BindAction(TEXT("UseMedkit"), IE_Pressed, this, &AFrontierCharacter::HandleUseMedkit);
    PlayerInputComponent->BindAction(TEXT("RepairVest"), IE_Pressed, this, &AFrontierCharacter::HandleRepairVest);
    PlayerInputComponent->BindAction(TEXT("RepairHelmet"), IE_Pressed, this, &AFrontierCharacter::HandleRepairHelmet);
    PlayerInputComponent->BindAction(TEXT("UseBandage"), IE_Pressed, this, &AFrontierCharacter::HandleBandage);
    PlayerInputComponent->BindAction(TEXT("UseSplint"), IE_Pressed, this, &AFrontierCharacter::HandleSplint);
    PlayerInputComponent->BindAction(TEXT("UseSurgeryKit"), IE_Pressed, this, &AFrontierCharacter::HandleSurgeryKit);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AFrontierCharacter::HandleInteract);
}

void AFrontierCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::X), Value);
}
void AFrontierCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::Y), Value);
}
void AFrontierCharacter::Turn(float Value)
{
    const UFrontierGameUserSettings* Settings = UFrontierGameUserSettings::GetFrontierSettings();
    const float Sensitivity = Settings ? Settings->MouseSensitivity : 1.0f;
    AddControllerYawInput(Value * Sensitivity);
}
void AFrontierCharacter::LookUp(float Value)
{
    const UFrontierGameUserSettings* Settings = UFrontierGameUserSettings::GetFrontierSettings();
    const float Sensitivity = Settings ? Settings->MouseSensitivity : 1.0f;
    const float Invert = (Settings && Settings->bInvertMouseY) ? -1.0f : 1.0f;
    AddControllerPitchInput(Value * Sensitivity * Invert);
}

void AFrontierCharacter::StartSprint()
{
    if (!bIsDead && !bIsCrouching && Stamina > 1.0f)
    {
        bIsSprinting = true;
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void AFrontierCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = bIsCrouching ? CrouchSpeed : WalkSpeed;
}

void AFrontierCharacter::HandleCrouchPressed()
{
    if (bIsDead) return;
    bIsCrouching = true;
    StopSprint();
    Crouch();
    GetCharacterMovement()->MaxWalkSpeed = CrouchSpeed;
}

void AFrontierCharacter::HandleCrouchReleased()
{
    bIsCrouching = false;
    UnCrouch();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AFrontierCharacter::UpdateMovementState(float DeltaSeconds)
{
    if (bIsDead) return;
    const bool bMoving = GetVelocity().SizeSquared2D() > 25.0f;
    const float InjurySpeedScale = HealthComponent ? (1.0f - HealthComponent->GetMovementPenalty()) : 1.0f;
    if (bIsSprinting && bMoving)
    {
        Stamina = FMath::Max(0.0f, Stamina - SprintStaminaDrainPerSecond * DeltaSeconds);
        LastSprintTime = GetWorld()->GetTimeSeconds();
        if (Stamina <= 0.0f) StopSprint();
    }
    else if (GetWorld()->GetTimeSeconds() - LastSprintTime >= StaminaRegenerationDelay)
    {
        Stamina = FMath::Min(MaximumStamina, Stamina + StaminaRegenerationPerSecond * DeltaSeconds);
    }

    if (bIsSprinting && Stamina <= 1.0f) StopSprint();
    GetCharacterMovement()->MaxWalkSpeed = (bIsSprinting ? SprintSpeed : (bIsCrouching ? CrouchSpeed : WalkSpeed)) * InjurySpeedScale;
}

void AFrontierCharacter::HandleReload()
{
    if (WeaponComponent) WeaponComponent->Reload();
}

void AFrontierCharacter::HandleUseMedkit()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("MEDKIT"))); return; }
    if (bIsDead || !HealthComponent || !InventoryComponent || !HealthComponent->IsAlive()) return;
    if (HealthComponent->GetHealth() >= HealthComponent->GetMaximumHealth()) return;
    const FName MedkitItemId(TEXT("MEDKIT"));
    if (InventoryComponent->GetItemCount(MedkitItemId) <= 0) return;
    const float Restored = HealthComponent->Heal(45.0f);
    if (Restored > 0.0f) InventoryComponent->RemoveItem(MedkitItemId, 1);
}

void AFrontierCharacter::HandleRepairVest()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("ARMOR_REPAIR_KIT"))); return; }
    if (bIsDead || !EquipmentComponent || !InventoryComponent) return;
    const FName Kit(TEXT("ARMOR_REPAIR_KIT"));
    if (InventoryComponent->GetItemCount(Kit) <= 0) return;
    if (EquipmentComponent->RepairArmor(false, 65.0f) > 0.0f) InventoryComponent->RemoveItem(Kit, 1);
}

void AFrontierCharacter::HandleRepairHelmet()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("HELMET_REPAIR_KIT"))); return; }
    if (bIsDead || !EquipmentComponent || !InventoryComponent) return;
    const FName Kit(TEXT("HELMET_REPAIR_KIT"));
    if (InventoryComponent->GetItemCount(Kit) <= 0) return;
    if (EquipmentComponent->RepairArmor(true, 65.0f) > 0.0f) InventoryComponent->RemoveItem(Kit, 1);
}

void AFrontierCharacter::HandleBandage()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("BANDAGE"))); return; }
    const FName Id(TEXT("BANDAGE"));
    if (!bIsDead && HealthComponent && InventoryComponent && InventoryComponent->GetItemCount(Id) > 0 && HealthComponent->TreatWithBandage()) InventoryComponent->RemoveItem(Id, 1);
}
void AFrontierCharacter::HandleSplint()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("SPLINT"))); return; }
    const FName Id(TEXT("SPLINT"));
    if (!bIsDead && HealthComponent && InventoryComponent && InventoryComponent->GetItemCount(Id) > 0 && HealthComponent->TreatWithSplint()) InventoryComponent->RemoveItem(Id, 1);
}
void AFrontierCharacter::HandleSurgeryKit()
{
    if (!HasAuthority()) { ServerUseMedicalItem(FName(TEXT("SURGERY_KIT"))); return; }
    const FName Id(TEXT("SURGERY_KIT"));
    if (!bIsDead && HealthComponent && InventoryComponent && InventoryComponent->GetItemCount(Id) > 0 && HealthComponent->TreatWithSurgeryKit()) InventoryComponent->RemoveItem(Id, 1);
}

void AFrontierCharacter::HandleInteract()
{
    if (!FirstPersonCamera || !GetWorld()) return;
    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * 250.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierInteractTrace), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AFrontierLootContainer* Container = Cast<AFrontierLootContainer>(Hit.GetActor()))
        {
            if (HasAuthority()) Container->TryLoot(this);
            else ServerTryLootContainer(Container);
        }
    }
}

void AFrontierCharacter::ServerTryLootContainer_Implementation(AFrontierLootContainer* Container)
{
    if (!IsValid(Container) || !FirstPersonCamera ||
        FVector::DistSquared(GetActorLocation(), Container->GetActorLocation()) > FMath::Square(350.0f))
    {
        return;
    }

    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * 250.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierServerLootValidation), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) &&
        Hit.GetActor() == Container)
    {
        Container->TryLoot(this);
    }
}

void AFrontierCharacter::ServerUseMedicalItem_Implementation(FName ItemId)
{
    if (ItemId == FName(TEXT("MEDKIT"))) HandleUseMedkit();
    else if (ItemId == FName(TEXT("ARMOR_REPAIR_KIT"))) HandleRepairVest();
    else if (ItemId == FName(TEXT("HELMET_REPAIR_KIT"))) HandleRepairHelmet();
    else if (ItemId == FName(TEXT("BANDAGE"))) HandleBandage();
    else if (ItemId == FName(TEXT("SPLINT"))) HandleSplint();
    else if (ItemId == FName(TEXT("SURGERY_KIT"))) HandleSurgeryKit();
}

void AFrontierCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFrontierCharacter, bIsDead);
}

void AFrontierCharacter::OnRep_Dead()
{
    if (bIsDead)
    {
        StopSprint();
        GetCharacterMovement()->DisableMovement();
        if (AController* PlayerController = GetController())
        {
            DisableInput(Cast<APlayerController>(PlayerController));
        }
    }
}

void AFrontierCharacter::HandlePlayerDeath()
{
    if (bIsDead) return;
    bIsDead = true;
    StopSprint();
    if (WeaponComponent) WeaponComponent->StopFire();
    GetCharacterMovement()->DisableMovement();
    if (AController* PlayerController = GetController())
    {
        DisableInput(Cast<APlayerController>(PlayerController));
    }
}
