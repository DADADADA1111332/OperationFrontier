#include "FrontierEnemyCharacter.h"

#include "FrontierEnemyAIController.h"
#include "FrontierHealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AFrontierEnemyCharacter::AFrontierEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    SetReplicateMovement(true);
    HealthComponent = CreateDefaultSubobject<UFrontierHealthComponent>(TEXT("HealthComponent"));
    AIControllerClass = AFrontierEnemyAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 280.0f;
}

void AFrontierEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (HealthComponent)
    {
        HealthComponent->OnDeath.AddDynamic(this, &AFrontierEnemyCharacter::HandleDeath);
    }
}

void AFrontierEnemyCharacter::HandleDeath()
{
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();
    }
    GetCharacterMovement()->DisableMovement();
    SetActorEnableCollision(false);
}
