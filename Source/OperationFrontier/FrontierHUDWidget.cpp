#include "FrontierHUDWidget.h"
#include "FrontierCharacter.h"
#include "FrontierHealthComponent.h"
#include "FrontierWeaponComponent.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Blueprint/WidgetTree.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void UFrontierHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    UVerticalBox* Root = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("HUDRoot"));
    WidgetTree->RootWidget = Root;

    StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StatusText"));
    StatusText->SetText(FText::FromString(TEXT("OPERATION: FRONTIER  |  HEALTH 100/100")));
    StatusText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    UVerticalBoxSlot* StatusSlot = Root->AddChildToVerticalBox(StatusText);
    StatusSlot->SetPadding(FMargin(18.0f, 18.0f, 0.0f, 4.0f));

    AmmoText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("AmmoText"));
    AmmoText->SetText(FText::FromString(TEXT("AMMO 30 / 120")));
    AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    UVerticalBoxSlot* AmmoSlot = Root->AddChildToVerticalBox(AmmoText);
    AmmoSlot->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 0.0f));
}

void UFrontierHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    AFrontierCharacter* Player = Cast<AFrontierCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player)
    {
        return;
    }

    if (StatusText && Player->GetHealthComponent())
    {
        const float Health = Player->GetHealthComponent()->GetHealth();
        const float MaxHealth = Player->GetHealthComponent()->GetMaximumHealth();
        StatusText->SetText(FText::FromString(FString::Printf(TEXT("OPERATION: FRONTIER  |  HEALTH %.0f / %.0f"), Health, MaxHealth)));
    }

    if (AmmoText && Player->GetWeaponComponent())
    {
        AmmoText->SetText(FText::FromString(FString::Printf(TEXT("AMMO %d / %d"), Player->GetWeaponComponent()->GetMagazineAmmo(), Player->GetWeaponComponent()->GetReserveAmmo())));
    }
}