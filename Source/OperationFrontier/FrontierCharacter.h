#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FrontierCharacter.generated.h"

class UCameraComponent;
class UFrontierHealthComponent;
class UFrontierInventoryComponent;
class UFrontierWeaponComponent;
class UFrontierEquipmentComponent;
class AFrontierLootContainer;

UCLASS()
class OPERATIONFRONTIER_API AFrontierCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AFrontierCharacter();
    UFUNCTION(BlueprintPure, Category="Gameplay")
    UFrontierHealthComponent* GetHealthComponent() const { return HealthComponent; }
    UFUNCTION(BlueprintPure, Category="Gameplay")
    UFrontierInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }
    UFUNCTION(BlueprintPure, Category="Gameplay")
    UFrontierWeaponComponent* GetWeaponComponent() const { return WeaponComponent; }
    UFUNCTION(BlueprintPure, Category="Gameplay")
    UFrontierEquipmentComponent* GetEquipmentComponent() const { return EquipmentComponent; }
    UFUNCTION(BlueprintPure, Category="Camera")
    UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCamera; }
    UFUNCTION(BlueprintPure, Category="Movement")
    float GetStamina() const { return Stamina; }
    UFUNCTION(BlueprintPure, Category="Movement")
    float GetMaximumStamina() const { return MaximumStamina; }
    UFUNCTION(BlueprintPure, Category="Movement")
    bool IsSprinting() const { return bIsSprinting; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void HandleCrouchPressed();
    void HandleCrouchReleased();
    void HandleReload();
    void HandleUseMedkit();
    void HandleRepairVest();
    void HandleRepairHelmet();
    void HandleBandage();
    void HandleSplint();
    void HandleSurgeryKit();
    void HandleInteract();

    UFUNCTION(Server, Reliable)
    void ServerTryLootContainer(AFrontierLootContainer* Container);

    UFUNCTION(Server, Reliable)
    void ServerUseMedicalItem(FName ItemId);
    UFUNCTION()
    void HandlePlayerDeath();

    UFUNCTION()
    void OnRep_Dead();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    void UpdateMovementState(float DeltaSeconds);

    UPROPERTY(ReplicatedUsing=OnRep_Dead)
    bool bIsDead = false;
    bool bIsSprinting = false;
    bool bIsCrouching = false;
    float Stamina = 100.0f;
    float LastSprintTime = -100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Gameplay")
    TObjectPtr<UFrontierHealthComponent> HealthComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Gameplay")
    TObjectPtr<UFrontierInventoryComponent> InventoryComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Gameplay")
    TObjectPtr<UFrontierWeaponComponent> WeaponComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Gameplay")
    TObjectPtr<UFrontierEquipmentComponent> EquipmentComponent;
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 360.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 620.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement", meta=(ClampMin="1.0"))
    float MaximumStamina = 100.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0.1"))
    float SprintStaminaDrainPerSecond = 22.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0.1"))
    float StaminaRegenerationPerSecond = 18.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0.0"))
    float StaminaRegenerationDelay = 1.25f;
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float CrouchSpeed = 180.0f;
};