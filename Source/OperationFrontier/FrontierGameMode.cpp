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

void AFrontierGameMode::CompleteExtraction(AFrontierCharacter* ExtractingPlayer)
{
    // This local profile commit is currently the single-player settlement path.
    // Multiplayer settlement must use authenticated per-player server persistence.
    if (!HasAuthority() || bExtractionCompleted || !IsValid(ExtractingPlayer) ||
        !ExtractingPlayer->GetInventoryComponent())
    {
        return;
    }

    UFrontierGameInstance* FrontierInstance = Cast<UFrontierGameInstance>(GetGameInstance());
    if (!FrontierInstance)
    {
        return;
    }

    if (FrontierInstance->CommitExtraction(ExtractingPlayer->GetInventoryComponent()->GetItems()))
    {
        ExtractingPlayer->GetInventoryComponent()->ClearInventory();
        bExtractionCompleted = true;
        UGameplayStatics::OpenLevel(this, FName(TEXT("L_FrontierLobby")));
    }
}
