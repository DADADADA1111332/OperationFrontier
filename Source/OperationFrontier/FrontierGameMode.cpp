#include "FrontierGameMode.h"
#include "FrontierCharacter.h"
#include "FrontierPlayerController.h"
#include "FrontierGameInstance.h"
#include "FrontierInventoryComponent.h"
#include "Kismet/GameplayStatics.h"

AFrontierGameMode::AFrontierGameMode()
{
    DefaultPawnClass = AFrontierCharacter::StaticClass();
    PlayerControllerClass = AFrontierPlayerController::StaticClass();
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