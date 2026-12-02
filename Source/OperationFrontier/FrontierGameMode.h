#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FrontierGameMode.generated.h"

UCLASS()
class OPERATIONFRONTIER_API AFrontierGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFrontierGameMode();

    UFUNCTION(BlueprintCallable, Category="Raid")
    void CompleteExtraction();

    UFUNCTION(BlueprintPure, Category="Raid")
    bool HasExtractionCompleted() const { return bExtractionCompleted; }

protected:
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Raid")
    bool bExtractionCompleted = false;
};
