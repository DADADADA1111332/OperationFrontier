#include "FrontierEnemyCharacter.h"

#include "FrontierEnemyAIController.h"
#include "FrontierHealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AFrontierEnemyCharacter::AFrontierEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    HealthComponent = CreateDefaultSubobject<UFrontierHealthComponent>(TEXT("HealthComponent"));
    AIControllerClass = AFrontierEnemyAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 280.0f;
}
