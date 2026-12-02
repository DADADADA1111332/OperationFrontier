#include "FrontierEnemyAIController.h"

#include "Engine/World.h"
#include "FrontierHealthComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AFrontierEnemyAIController::AFrontierEnemyAIController()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AFrontierEnemyAIController::BeginPlay()
{
    Super::BeginPlay();
    GetWorld()->GetTimerManager().SetTimer(BehaviorTimerHandle, this,
        &AFrontierEnemyAIController::UpdateBehavior, 0.25f, true);
}

bool AFrontierEnemyAIController::CanSeeTarget(AActor* Target) const
{
    if (!IsValid(Target) || !GetPawn() || !GetWorld())
    {
        return false;
    }

    const FVector Start = GetPawn()->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
    const FVector End = Target->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierEnemySight), true, GetPawn());
    FHitResult Hit;

    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        return true;
    }
    return Hit.GetActor() == Target;
}

void AFrontierEnemyAIController::UpdateBehavior()
{
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    APawn* ControlledPawn = GetPawn();
    if (!IsValid(Player) || !IsValid(ControlledPawn))
    {
        return;
    }

    const float Distance = FVector::Dist(ControlledPawn->GetActorLocation(), Player->GetActorLocation());
    const bool bVisible = Distance <= DetectionRange && CanSeeTarget(Player);

    if (bVisible)
    {
        CurrentTarget = Player;
        LastKnownLocation = Player->GetActorLocation();
        SetFocus(Player);

        if (Distance > AttackRange)
        {
            MoveToActor(Player, AttackRange * 0.75f, true, true, true, nullptr, true);
        }
        else
        {
            StopMovement();
            if (!GetWorld()->GetTimerManager().IsTimerActive(AttackTimerHandle))
            {
                TryAttackTarget();
                GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this,
                    &AFrontierEnemyAIController::TryAttackTarget, AttackInterval, true);
            }
        }
    }
    else
    {
        GetWorld()->GetTimerManager().ClearTimer(AttackTimerHandle);
        if (CurrentTarget.IsValid())
        {
            ClearFocus(EAIFocusPriority::Gameplay);
            MoveToLocation(LastKnownLocation, 100.0f, true, true, true, false, nullptr, true);
            CurrentTarget.Reset();
        }
    }
}

void AFrontierEnemyAIController::TryAttackTarget()
{
    AActor* Target = CurrentTarget.Get();
    if (!IsValid(Target) || !GetPawn() ||
        FVector::Dist(GetPawn()->GetActorLocation(), Target->GetActorLocation()) > AttackRange ||
        !CanSeeTarget(Target))
    {
        return;
    }

    UFrontierHealthComponent* Health = Target->FindComponentByClass<UFrontierHealthComponent>();
    if (Health && Health->IsAlive())
    {
        Health->ApplyDamage(AttackDamage);
    }
}
