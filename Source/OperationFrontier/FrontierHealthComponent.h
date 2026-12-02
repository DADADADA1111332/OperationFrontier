#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FrontierHealthComponent.generated.h"

UENUM(BlueprintType)
enum class EFrontierBodyPart : uint8 { Head, Torso, LeftArm, RightArm, LeftLeg, RightLeg };

USTRUCT(BlueprintType)
struct FFrontierBodyInjury
{
    GENERATED_BODY()
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Severity = 0.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bBleeding = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFrontierHealthChanged, float, CurrentHealth, float, MaximumHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FFrontierDeath);

UCLASS(ClassGroup=(Frontier), meta=(BlueprintSpawnableComponent))
class OPERATIONFRONTIER_API UFrontierHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFrontierHealthComponent();

    UFUNCTION(BlueprintCallable, Category="Health")
    float ApplyDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Health")
    float ApplyBallisticDamage(float DamageAmount, int32 ArmorPenetration, bool bHeadshot);

    UFUNCTION(BlueprintCallable, Category="Health")
    float Heal(float HealAmount);

    UFUNCTION(BlueprintPure, Category="Health")
    float GetHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Health")
    float GetMaximumHealth() const { return MaximumHealth; }

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsAlive() const { return CurrentHealth > 0.0f; }

    UPROPERTY(BlueprintAssignable, Category="Health")
    FFrontierHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FFrontierDeath OnDeath;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health", meta=(ClampMin="1.0"))
    float MaximumHealth = 100.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;

private:
    bool bDeathEventSent = false;
};
