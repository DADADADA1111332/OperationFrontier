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
    float ApplyBallisticDamage(float DamageAmount, int32 ArmorPenetration, bool bHeadshot, FName HitBone = NAME_None);
    UFUNCTION(BlueprintCallable, Category="Medical") bool TreatWithBandage();
    UFUNCTION(BlueprintCallable, Category="Medical") bool TreatWithSplint();
    UFUNCTION(BlueprintCallable, Category="Medical") bool TreatWithSurgeryKit();
    UFUNCTION(BlueprintPure, Category="Medical") float GetInjurySeverity(EFrontierBodyPart Part) const;
    UFUNCTION(BlueprintPure, Category="Medical") bool HasBleeding() const { return bAnyBleeding; }
    UFUNCTION(BlueprintPure, Category="Medical") float GetMovementPenalty() const;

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
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health", meta=(ClampMin="1.0"))
    float MaximumHealth = 100.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;

private:
    void AddInjury(EFrontierBodyPart Part, float Damage, bool bHeadshot);
    FFrontierBodyInjury& GetInjuryRef(EFrontierBodyPart Part);
    const FFrontierBodyInjury& GetInjury(EFrontierBodyPart Part) const;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Medical", meta=(AllowPrivateAccess="true"))
    TMap<EFrontierBodyPart, FFrontierBodyInjury> BodyInjuries;
    bool bAnyBleeding = false;
    float BleedTickAccumulator = 0.0f;
    bool bDeathEventSent = false;
};
