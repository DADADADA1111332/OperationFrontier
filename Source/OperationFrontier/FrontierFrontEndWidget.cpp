#include "FrontierFrontEndWidget.h"

#include "FrontierGameInstance.h"
#include "FrontierEquipmentCatalog.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/ComboBoxString.h"
#include "Components/EditableTextBox.h"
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

    UTextBlock* EconomyTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("EconomyTitle"));
    EconomyTitle->SetText(FText::FromString(TEXT("QUARTERMASTER  |  BUY & CRAFT")));
    FSlateFontInfo EconomyFont = EconomyTitle->GetFont();
    EconomyFont.Size = 20;
    EconomyTitle->SetFont(EconomyFont);
    Menu->AddChildToVerticalBox(EconomyTitle)->SetPadding(FMargin(0.0f, 26.0f, 0.0f, 8.0f));

    EconomyItemList = WidgetTree->ConstructWidget<UComboBoxString>(UComboBoxString::StaticClass(), TEXT("EconomyItemList"));
    Menu->AddChildToVerticalBox(EconomyItemList)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 6.0f));
    auto AddEconomyOption = [this](FName Id, const FText& Name)
    {
        if (EconomyItemList)
        {
            const FString DisplayName = Name.ToString();
            EconomyItemList->AddOption(DisplayName);
            EconomyOptionToItemId.Add(DisplayName, Id);
        }
    };
    for (const FFrontierWeaponDefinition& Item : UFrontierEquipmentCatalog::GetWeapons()) AddEconomyOption(Item.Id, Item.DisplayName);
    for (const FFrontierArmorDefinition& Item : UFrontierEquipmentCatalog::GetArmor()) AddEconomyOption(Item.Id, Item.DisplayName);
    for (const FFrontierAmmoDefinition& Item : UFrontierEquipmentCatalog::GetAmmo()) AddEconomyOption(Item.Id, Item.DisplayName);
    for (const FFrontierAttachmentDefinition& Item : UFrontierEquipmentCatalog::GetAttachments()) AddEconomyOption(Item.Id, Item.DisplayName);
    if (const UFrontierGameInstance* Profile = Cast<UFrontierGameInstance>(GetWorld() ? GetWorld()->GetGameInstance() : nullptr))
    {
        const FName UtilityIds[] = { FName(TEXT("SCRAP_METAL")), FName(TEXT("POLYMER")), FName(TEXT("ELECTRONICS")), FName(TEXT("CHEMICALS")), FName(TEXT("MEDKIT")), FName(TEXT("ARMOR_REPAIR_KIT")), FName(TEXT("HELMET_REPAIR_KIT")), FName(TEXT("BANDAGE")), FName(TEXT("SPLINT")), FName(TEXT("SURGERY_KIT")) };
        for (FName Id : UtilityIds) AddEconomyOption(Id, Profile->GetItemDisplayName(Id));
    }
    if (EconomyItemList->GetOptionCount() > 0) EconomyItemList->SetSelectedIndex(0);
    EconomyItemList->OnSelectionChanged.AddDynamic(this, &UFrontierFrontEndWidget::HandleItemSelectionChanged);

    QuantityInput = WidgetTree->ConstructWidget<UEditableTextBox>(UEditableTextBox::StaticClass(), TEXT("EconomyQuantity"));
    QuantityInput->SetText(FText::FromString(TEXT("1")));
    QuantityInput->SetHintText(FText::FromString(TEXT("Quantity / craft batches")));
    Menu->AddChildToVerticalBox(QuantityInput)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));

    UButton* BuyButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("BuyItemButton"));
    UTextBlock* BuyLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("BuyItemLabel"));
    BuyLabel->SetText(FText::FromString(TEXT("BUY  |  PURCHASE TO STASH")));
    BuyLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.06f, 0.08f, 0.09f, 1.0f)));
    BuyButton->AddChild(BuyLabel);
    Menu->AddChildToVerticalBox(BuyButton)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 6.0f));
    BuyButton->OnClicked.AddDynamic(this, &UFrontierFrontEndWidget::HandleBuyClicked);

    UButton* CraftButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("CraftItemButton"));
    UTextBlock* CraftLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CraftItemLabel"));
    CraftLabel->SetText(FText::FromString(TEXT("CRAFT  |  CONSUME MATERIALS")));
    CraftLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.06f, 0.08f, 0.09f, 1.0f)));
    CraftButton->AddChild(CraftLabel);
    Menu->AddChildToVerticalBox(CraftButton)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));
    CraftButton->OnClicked.AddDynamic(this, &UFrontierFrontEndWidget::HandleCraftClicked);

    EconomyStatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("EconomyStatus"));
    EconomyStatusText->SetColorAndOpacity(FSlateColor(FLinearColor(0.75f, 0.86f, 0.90f, 1.0f)));
    EconomyStatusText->SetAutoWrapText(true);
    Menu->AddChildToVerticalBox(EconomyStatusText)->SetPadding(FMargin(0.0f, 4.0f, 0.0f, 8.0f));
    StashSummaryText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StashSummary"));
    StashSummaryText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    StashSummaryText->SetAutoWrapText(true);
    Menu->AddChildToVerticalBox(StashSummaryText);
    RefreshEconomySummary(FText::FromString(TEXT("Select an item to view its price and crafting options.")));
}

void UFrontierFrontEndWidget::HandleDeployClicked()
{
    UGameplayStatics::OpenLevel(this, FName(TEXT("L_FrontierIndustrial")));
}

void UFrontierFrontEndWidget::HandleQuitClicked()
{
    UGameplayStatics::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

FName UFrontierFrontEndWidget::GetSelectedItemId() const
{
    if (!EconomyItemList) return NAME_None;
    const FName* ItemId = EconomyOptionToItemId.Find(EconomyItemList->GetSelectedOption());
    return ItemId ? *ItemId : NAME_None;
}

int32 UFrontierFrontEndWidget::GetRequestedQuantity() const
{
    if (!QuantityInput) return 1;
    return FMath::Clamp(FCString::Atoi(*QuantityInput->GetText().ToString()), 1, 99);
}

void UFrontierFrontEndWidget::RefreshEconomySummary(const FText& Message)
{
    const UFrontierGameInstance* Profile = Cast<UFrontierGameInstance>(GetWorld() ? GetWorld()->GetGameInstance() : nullptr);
    if (!Profile) return;
    if (ProfileText)
    {
        ProfileText->SetText(FText::FromString(FString::Printf(TEXT("CREDITS  %d     |     SUCCESSFUL EXTRACTIONS  %d     |     STASH STACKS  %d"), Profile->GetCredits(), Profile->GetSuccessfulExtractions(), Profile->GetStashItems().Num())));
    }
    const FName ItemId = GetSelectedItemId();
    const FString Detail = ItemId.IsNone() ? TEXT("Choose an item.") : FString::Printf(TEXT("%s | Purchase: %d credits each\\n%s"), *Profile->GetItemDisplayName(ItemId).ToString(), Profile->GetItemPrice(ItemId), *Profile->GetCraftingRecipeDescription(ItemId).ToString());
    if (EconomyStatusText)
    {
        const FString Prefix = Message.IsEmpty() ? TEXT("") : Message.ToString() + TEXT("\\n");
        EconomyStatusText->SetText(FText::FromString(Prefix + Detail + FString::Printf(TEXT("\\nAvailable credits: %d"), Profile->GetCredits())));
    }
    if (StashSummaryText)
    {
        FString Summary = TEXT("STASH / MATERIALS\\n");
        const TArray<FFrontierInventoryEntry> Items = Profile->GetStashItems();
        if (Items.IsEmpty()) Summary += TEXT("Empty");
        else for (int32 Index = 0; Index < FMath::Min(Items.Num(), 12); ++Index) Summary += FString::Printf(TEXT("%s x%d\\n"), *Profile->GetItemDisplayName(Items[Index].ItemId).ToString(), Items[Index].Quantity);
        if (Items.Num() > 12) Summary += FString::Printf(TEXT("... and %d more stacks"), Items.Num() - 12);
        StashSummaryText->SetText(FText::FromString(Summary));
    }
}

void UFrontierFrontEndWidget::HandleItemSelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType) { RefreshEconomySummary(); }

void UFrontierFrontEndWidget::HandleBuyClicked()
{
    UFrontierGameInstance* Profile = Cast<UFrontierGameInstance>(GetWorld() ? GetWorld()->GetGameInstance() : nullptr);
    const FName ItemId = GetSelectedItemId();
    const bool bSuccess = Profile && !ItemId.IsNone() && Profile->BuyItem(ItemId, GetRequestedQuantity());
    RefreshEconomySummary(FText::FromString(bSuccess ? TEXT("Purchase complete. Items added to stash.") : TEXT("Purchase failed: check credits, item and quantity.")));
}

void UFrontierFrontEndWidget::HandleCraftClicked()
{
    UFrontierGameInstance* Profile = Cast<UFrontierGameInstance>(GetWorld() ? GetWorld()->GetGameInstance() : nullptr);
    const FName ItemId = GetSelectedItemId();
    const bool bSuccess = Profile && !ItemId.IsNone() && Profile->CraftItem(ItemId, GetRequestedQuantity());
    RefreshEconomySummary(FText::FromString(bSuccess ? TEXT("Craft complete. Materials consumed and output stored.") : TEXT("Craft failed: unsupported recipe or insufficient materials.")));
}
