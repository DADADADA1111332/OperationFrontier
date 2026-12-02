#include "FrontierGameMode.h"
#include "FrontierCharacter.h"

AFrontierGameMode::AFrontierGameMode()
{
    DefaultPawnClass = AFrontierCharacter::StaticClass();
}
