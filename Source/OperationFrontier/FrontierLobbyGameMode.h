#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FrontierLobbyGameMode.generated.h"

/** Menu-only mode: no pawn is spawned while the player is in the front end. */
UCLASS()
class OPERATIONFRONTIER_API AFrontierLobbyGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFrontierLobbyGameMode();
};
