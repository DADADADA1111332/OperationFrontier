#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "TimerManager.h"
#include "FrontierEnemyAIController.generated.h"

UCLASS()
class OPERATIONFRONTIER_API AFrontierEnemyAIController : public AAIController
{
    GENERATED_BODY()

public:
    AFrontierEnemyAIController();

protected:
    virtual void BeginPlay() override;

private:
    void UpdateBehavior();
    bool CanSeeTarget(AActor* Target) const;
    void TryAttackTarget();

    TWeakObjectPtr<AActor> CurrentTarget;
    FVector LastKnownLocation = FVector::ZeroVector;
    FTimerHandle BehaviorTimerHandle;
    FTimerHandle AttackTimerHandle;

    UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="100.0"))
    float DetectionRange = 1800.0f;

    UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="50.0"))
    float AttackRange = 220.0f;

    UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="0.1"))
    float AttackInterval = 1.2f;

    UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="0.1"))
    float AttackDamage = 12.0f;
};
