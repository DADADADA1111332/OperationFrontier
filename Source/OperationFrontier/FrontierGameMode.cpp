#include "FrontierGameMode.h"
#include "FrontierCharacter.h"
#include "FrontierGameInstance.h"
#include "FrontierInventoryComponent.h"
#include "Kismet/GameplayStatics.h"

AFrontierGameMode::AFrontierGameMode()
{
    DefaultPawnClass = AFrontierCharacter::StaticClass();
}

void AFrontierGameMode::CompleteExtraction()
{
    if (bExtractionCompleted)
    {
        return;
    }

    AFrontierCharacter* Player = Cast<AFrontierCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    UFrontierGameInstance* FrontierInstance = Cast<UFrontierGameInstance>(GetGameInstance());
    if (!Player || !Player->InventoryComponent || !FrontierInstance)
    {
        return;
    }

    if (FrontierInstance->CommitExtraction(Player->InventoryComponent->GetItems()))
    {
        Player->InventoryComponent->ClearInventory();
        bExtractionCompleted = true;
    }
}
