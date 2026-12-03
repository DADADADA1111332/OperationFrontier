#include "FrontierPlayerController.h"
#include "FrontierFrontEndWidget.h"
#include "FrontierHUDWidget.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"

void AFrontierPlayerController::BeginPlay()
{
    Super::BeginPlay();
    const FString CurrentLevel = UGameplayStatics::GetCurrentLevelName(this, true);
    if (CurrentLevel.Equals(TEXT("L_FrontierLobby"), ESearchCase::IgnoreCase))
    {
        bShowMouseCursor = true;
        SetInputMode(FInputModeUIOnly());
        if (UFrontierFrontEndWidget* FrontEnd = CreateWidget<UFrontierFrontEndWidget>(this, UFrontierFrontEndWidget::StaticClass()))
        {
            FrontEnd->AddToViewport(100);
        }
        return;
    }

    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
    if (PlayerCameraManager)
    {
        PlayerCameraManager->StartCameraFade(1.0f, 0.0f, 1.25f, FLinearColor::Black, false, true);
    }

    if (UFrontierHUDWidget* HUD = CreateWidget<UFrontierHUDWidget>(this, UFrontierHUDWidget::StaticClass()))
    {
        HUD->AddToViewport(10);
    }
}

void AFrontierPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (InputComponent)
    {
        InputComponent->BindAction(TEXT("Restart"), IE_Pressed, this, &AFrontierPlayerController::RestartRaid);
    }
}

void AFrontierPlayerController::RestartRaid()
{
    const FString CurrentLevel = UGameplayStatics::GetCurrentLevelName(this, true);
    if (!CurrentLevel.IsEmpty() && !CurrentLevel.Equals(TEXT("L_FrontierLobby"), ESearchCase::IgnoreCase))
    {
        UGameplayStatics::OpenLevel(this, FName(*CurrentLevel));
    }
}
