#include "FrontierFrontEndWidget.h"

#include "FrontierGameInstance.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void UFrontierFrontEndWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree) return;

    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("FrontEndCanvas"));
    WidgetTree->RootWidget = Canvas;

    UVerticalBox* Menu = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MainMenu"));
    UCanvasPanelSlot* MenuSlot = Canvas->AddChildToCanvas(Menu);
    MenuSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
    MenuSlot->SetAlignment(FVector2D(0.5f, 0.5f));
    MenuSlot->SetPosition(FVector2D(0.0f, 0.0f));
    MenuSlot->SetAutoSize(true);

    UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GameTitle"));
    Title->SetText(FText::FromString(TEXT("OPERATION: FRONTIER")));
    Title->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.95f, 1.0f, 1.0f)));
    FSlateFontInfo TitleFont = Title->GetFont();
    TitleFont.Size = 34;
    Title->SetFont(TitleFont);
    Menu->AddChildToVerticalBox(Title)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 12.0f));

    UTextBlock* Subtitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("FrontEndSubtitle"));
    Subtitle->SetText(FText::FromString(TEXT("TACTICAL EXTRACTION  |  FRONTIER INDUSTRIAL")));
    Subtitle->SetColorAndOpacity(FSlateColor(FLinearColor(0.55f, 0.72f, 0.82f, 1.0f)));
    Menu->AddChildToVerticalBox(Subtitle)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 20.0f));

    ProfileText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ProfileSummary"));
    if (const UFrontierGameInstance* Profile = Cast<UFrontierGameInstance>(GetWorld() ? GetWorld()->GetGameInstance() : nullptr))
    {
        ProfileText->SetText(FText::FromString(FString::Printf(
            TEXT("CREDITS  %d     |     SUCCESSFUL EXTRACTIONS  %d     |     STASH STACKS  %d"),
            Profile->GetCredits(), Profile->GetSuccessfulExtractions(), Profile->GetStashItems().Num())));
    }
    else
    {
        ProfileText->SetText(FText::FromString(TEXT("LOCAL PROFILE")));
    }
    ProfileText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Menu->AddChildToVerticalBox(ProfileText)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 22.0f));

    DeployButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("DeployButton"));
    UTextBlock* DeployLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("DeployLabel"));
    DeployLabel->SetText(FText::FromString(TEXT("DEPLOY  |  FRONTIER INDUSTRIAL")));
    DeployLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.06f, 0.08f, 0.09f, 1.0f)));
    DeployButton->AddChild(DeployLabel);
    Menu->AddChildToVerticalBox(DeployButton)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 10.0f));
    DeployButton->OnClicked.AddDynamic(this, &UFrontierFrontEndWidget::HandleDeployClicked);

    QuitButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("QuitButton"));
    UTextBlock* QuitLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("QuitLabel"));
    QuitLabel->SetText(FText::FromString(TEXT("EXIT GAME")));
    QuitLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.06f, 0.08f, 0.09f, 1.0f)));
    QuitButton->AddChild(QuitLabel);
    Menu->AddChildToVerticalBox(QuitButton)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 0.0f));
    QuitButton->OnClicked.AddDynamic(this, &UFrontierFrontEndWidget::HandleQuitClicked);
}

void UFrontierFrontEndWidget::HandleDeployClicked()
{
    UGameplayStatics::OpenLevel(this, FName(TEXT("L_FrontierIndustrial")));
}

void UFrontierFrontEndWidget::HandleQuitClicked()
{
    UGameplayStatics::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
