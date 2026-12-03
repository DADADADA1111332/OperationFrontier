#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ComboBoxString.h"
#include "FrontierFrontEndWidget.generated.h"

class UButton;
class UTextBlock;
class UComboBoxString;
class UEditableTextBox;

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
    UFUNCTION() void HandleBuyClicked();
    UFUNCTION() void HandleCraftClicked();
    UFUNCTION() void HandleItemSelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
    FName GetSelectedItemId() const;
    int32 GetRequestedQuantity() const;
    void RefreshEconomySummary(const FText& Message = FText::GetEmpty());

    UPROPERTY()
    TObjectPtr<UButton> DeployButton;

    UPROPERTY()
    TObjectPtr<UButton> QuitButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> ProfileText;
    UPROPERTY() TObjectPtr<UComboBoxString> EconomyItemList;
    UPROPERTY() TObjectPtr<UEditableTextBox> QuantityInput;
    UPROPERTY() TObjectPtr<UTextBlock> EconomyStatusText;
    UPROPERTY() TObjectPtr<UTextBlock> StashSummaryText;
};
