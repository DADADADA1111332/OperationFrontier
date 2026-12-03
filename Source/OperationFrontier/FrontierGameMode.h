#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FrontierGameMode.generated.h"

class APlayerController;

UCLASS()
class OPERATIONFRONTIER_API AFrontierGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFrontierGameMode();

    /** Design target: at least 16 human players in a map instance. */
    static constexpr int32 TargetMinimumPlayersPerMatch = 16;

    /** Squad size is fixed at three players. */
    static constexpr int32 MaxPlayersPerSquad = 3;

    virtual void PostLogin(APlayerController* NewPlayer) override;

    UFUNCTION(BlueprintCallable, Category="Raid")
    void CompleteExtraction();

    UFUNCTION(BlueprintPure, Category="Raid")
    bool HasExtractionCompleted() const { return bExtractionCompleted; }

protected:
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Raid")
    bool bExtractionCompleted = false;
};
