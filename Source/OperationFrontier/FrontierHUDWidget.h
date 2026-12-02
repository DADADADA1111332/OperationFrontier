#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FrontierHUDWidget.generated.h"

class UTextBlock;

UCLASS()
class OPERATIONFRONTIER_API UFrontierHUDWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    TObjectPtr<UTextBlock> StatusText;
    UPROPERTY()
    TObjectPtr<UTextBlock> StaminaText;
    UPROPERTY()
    TObjectPtr<UTextBlock> ArmorText;
    UPROPERTY()
    TObjectPtr<UTextBlock> InjuryText;
    UPROPERTY()
    TObjectPtr<UTextBlock> AmmoText;
    UPROPERTY()
    TObjectPtr<UTextBlock> InventoryText;
    UPROPERTY()
    TObjectPtr<UTextBlock> ContextText;
};