#include "FrontierLobbyGameMode.h"
#include "FrontierPlayerController.h"
#include "FrontierPlayerState.h"

AFrontierLobbyGameMode::AFrontierLobbyGameMode()
{
    DefaultPawnClass = nullptr;
    PlayerControllerClass = AFrontierPlayerController::StaticClass();
    PlayerStateClass = AFrontierPlayerState::StaticClass();
}
