#include "FrontierPlayerController.h"
#include "FrontierHUDWidget.h"

void AFrontierPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());

    if (UFrontierHUDWidget* HUD = CreateWidget<UFrontierHUDWidget>(this, UFrontierHUDWidget::StaticClass()))
    {
        HUD->AddToViewport(10);
    }
}