#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FrontierInventoryComponent.h"
#include "FrontierSaveGame.generated.h"

UCLASS()
class OPERATIONFRONTIER_API UFrontierSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int32 SaveVersion = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    TArray<FFrontierInventoryEntry> StashItems;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int32 SuccessfulExtractions = 0;\n\n    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")\n    int32 Credits = 5000;
};
