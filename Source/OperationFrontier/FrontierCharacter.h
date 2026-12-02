#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FrontierCharacter.generated.h"

class UCameraComponent;
class UFrontierHealthComponent;
class UFrontierInventoryComponent;
class UFrontierWeaponComponent;
class UFrontierEquipmentComponent;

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

protected:
    virtual void BeginPlay() override;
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
    void HandleInteract();
    UFUNCTION()
    void HandlePlayerDeath();

    bool bIsDead = false;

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
};