#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FrontierGameMode.generated.h"

class APlayerController;
class AFrontierCharacter;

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

    /** Commit the inventory of the player who actually reached this extraction. */
    UFUNCTION(BlueprintCallable, Category="Raid")
    void CompleteExtraction(AFrontierCharacter* ExtractingPlayer);

    UFUNCTION(BlueprintPure, Category="Raid")
    bool HasExtractionCompleted() const { return bExtractionCompleted; }

protected:
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Raid")
    bool bExtractionCompleted = false;
};
