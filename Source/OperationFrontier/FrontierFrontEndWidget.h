#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FrontierFrontEndWidget.generated.h"

class UButton;
class UTextBlock;

/** Lightweight native front-end menu; does not depend on external art assets. */
UCLASS()
class OPERATIONFRONTIER_API UFrontierFrontEndWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void HandleDeployClicked();

    UFUNCTION()
    void HandleQuitClicked();

    UPROPERTY()
    TObjectPtr<UButton> DeployButton;

    UPROPERTY()
    TObjectPtr<UButton> QuitButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> ProfileText;
};
