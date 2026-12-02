#include "FrontierGameInstance.h"
#include "FrontierGameUserSettings.h"

#include "FrontierSaveGame.h"
#include "Kismet/GameplayStatics.h"

const FString UFrontierGameInstance::SaveSlotName = TEXT("FrontierProfile");

void UFrontierGameInstance::Init()
{
    Super::Init();
    LoadProfile();
    if (UFrontierGameUserSettings* Settings = UFrontierGameUserSettings::GetFrontierSettings())
    {
        Settings->SetLanguageCulture(Settings->LanguageCulture);
    }
}

void UFrontierGameInstance::LoadProfile()
{
    if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
    {
        return;
    }

    UFrontierSaveGame* Save = Cast<UFrontierSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));
    if (Save)
    {
        StashItems = Save->StashItems;
        SuccessfulExtractions = FMath::Max(0, Save->SuccessfulExtractions);
    }
}

void UFrontierGameInstance::DepositItems(const TArray<FFrontierInventoryEntry>& Items)
{
    for (const FFrontierInventoryEntry& Incoming : Items)
    {
        if (Incoming.ItemId.IsNone() || Incoming.Quantity <= 0)
        {
            continue;
        }

        int32 Remaining = Incoming.Quantity;
        for (FFrontierInventoryEntry& Existing : StashItems)
        {
            if (Existing.ItemId != Incoming.ItemId || Existing.Quantity >= Existing.MaxStack)
            {
                continue;
            }

            const int32 Added = FMath::Min(Remaining, Existing.MaxStack - Existing.Quantity);
            Existing.Quantity += Added;
            Remaining -= Added;
            if (Remaining <= 0)
            {
                break;
            }
        }

        while (Remaining > 0)
        {
            FFrontierInventoryEntry NewEntry = Incoming;
            NewEntry.MaxStack = FMath::Max(1, Incoming.MaxStack);
            NewEntry.Quantity = FMath::Min(Remaining, NewEntry.MaxStack);
            Remaining -= NewEntry.Quantity;
            StashItems.Add(NewEntry);
        }
    }
}

void UFrontierGameInstance::RegisterSuccessfulExtraction()
{
    ++SuccessfulExtractions;
}

bool UFrontierGameInstance::SaveProfile()
{
    UFrontierSaveGame* Save = Cast<UFrontierSaveGame>(UGameplayStatics::CreateSaveGameObject(UFrontierSaveGame::StaticClass()));
    if (!Save)
    {
        return false;
    }

    Save->StashItems = StashItems;
    Save->SuccessfulExtractions = SuccessfulExtractions;
    return UGameplayStatics::SaveGameToSlot(Save, SaveSlotName, 0);
}

bool UFrontierGameInstance::CommitExtraction(const TArray<FFrontierInventoryEntry>& Items)
{
    const TArray<FFrontierInventoryEntry> PreviousStash = StashItems;
    const int32 PreviousExtractionCount = SuccessfulExtractions;

    DepositItems(Items);
    RegisterSuccessfulExtraction();

    if (SaveProfile())
    {
        return true;
    }

    StashItems = PreviousStash;
    SuccessfulExtractions = PreviousExtractionCount;
    return false;
}
