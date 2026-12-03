#include "FrontierGameMode.h"
#include "FrontierCharacter.h"
#include "FrontierPlayerController.h"
#include "FrontierPlayerState.h"
#include "FrontierGameInstance.h"
#include "FrontierInventoryComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

AFrontierGameMode::AFrontierGameMode()
{
    DefaultPawnClass = AFrontierCharacter::StaticClass();
    PlayerControllerClass = AFrontierPlayerController::StaticClass();
    PlayerStateClass = AFrontierPlayerState::StaticClass();
}

void AFrontierGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    // Squad assignment is authoritative and happens only on the server.
    if (!HasAuthority() || !NewPlayer || !GameState)
    {
        return;
    }

    AFrontierPlayerState* JoiningPlayerState = Cast<AFrontierPlayerState>(NewPlayer->PlayerState);
    if (!JoiningPlayerState)
    {
        return;
    }

    TArray<int32> SquadCounts;
    for (APlayerState* ExistingPlayerState : GameState->PlayerArray)
    {
        if (!ExistingPlayerState || ExistingPlayerState == JoiningPlayerState)
        {
            continue;
        }

        const AFrontierPlayerState* ExistingFrontierState = Cast<AFrontierPlayerState>(ExistingPlayerState);
        if (!ExistingFrontierState || !ExistingFrontierState->HasSquadAssignment())
        {
            continue;
        }

        const int32 ExistingSquad = ExistingFrontierState->GetSquadIndex();
        if (ExistingSquad >= SquadCounts.Num())
        {
            SquadCounts.SetNum(ExistingSquad + 1);
        }
        ++SquadCounts[ExistingSquad];
    }

    int32 AssignedSquad = 0;
    while (SquadCounts.IsValidIndex(AssignedSquad)
        && SquadCounts[AssignedSquad] >= MaxPlayersPerSquad)
    {
        ++AssignedSquad;
    }

    JoiningPlayerState->SetSquadIndex(AssignedSquad);
}

void AFrontierGameMode::CompleteExtraction()
{
    if (bExtractionCompleted)
    {
        return;
    }

    AFrontierCharacter* Player = Cast<AFrontierCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    UFrontierGameInstance* FrontierInstance = Cast<UFrontierGameInstance>(GetGameInstance());
    if (!Player || !Player->GetInventoryComponent() || !FrontierInstance)
    {
        return;
    }

    if (FrontierInstance->CommitExtraction(Player->GetInventoryComponent()->GetItems()))
    {
        Player->GetInventoryComponent()->ClearInventory();
        bExtractionCompleted = true;
    }
}
