#include "FrontierHUDWidget.h"
#include "Camera/CameraComponent.h"
#include "FrontierCharacter.h"
#include "FrontierHealthComponent.h"
#include "FrontierEquipmentComponent.h"
#include "FrontierEquipmentCatalog.h"
#include "FrontierWeaponComponent.h"
#include "FrontierInventoryComponent.h"
#include "FrontierLootContainer.h"
#include "FrontierExtractionZone.h"
#include "EngineUtils.h"
#include "FrontierGameMode.h"
#include "Engine/World.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Blueprint/WidgetTree.h"
#include "Kismet/GameplayStatics.h"

void UFrontierHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree) return;

    UVerticalBox* Root = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("HUDRoot"));
    WidgetTree->RootWidget = Root;

    StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StatusText"));
    StatusText->SetText(FText::FromString(TEXT("OPERATION: FRONTIER  |  HEALTH 100 / 100")));
    StatusText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Root->AddChildToVerticalBox(StatusText)->SetPadding(FMargin(18.0f, 18.0f, 0.0f, 4.0f));

    StaminaText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StaminaText"));
    StaminaText->SetColorAndOpacity(FSlateColor(FLinearColor(0.35f, 0.9f, 0.55f, 1.0f)));
    Root->AddChildToVerticalBox(StaminaText)->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 2.0f));

    ArmorText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ArmorText"));
    ArmorText->SetColorAndOpacity(FSlateColor(FLinearColor(0.45f, 0.75f, 1.0f, 1.0f)));
    Root->AddChildToVerticalBox(ArmorText)->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 2.0f));

    InjuryText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("InjuryText"));
    InjuryText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.55f, 0.35f, 1.0f)));
    Root->AddChildToVerticalBox(InjuryText)->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 2.0f));

    AmmoText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("AmmoText"));
    AmmoText->SetText(FText::FromString(TEXT("AMMO 30 / 120")));
    AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Root->AddChildToVerticalBox(AmmoText)->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 2.0f));

    InventoryText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("InventoryText"));
    InventoryText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Root->AddChildToVerticalBox(InventoryText)->SetPadding(FMargin(18.0f, 2.0f, 0.0f, 0.0f));

    ContextText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ContextText"));
    ContextText->SetColorAndOpacity(FSlateColor(FLinearColor(0.8f, 0.9f, 1.0f, 1.0f)));
    Root->AddChildToVerticalBox(ContextText)->SetPadding(FMargin(18.0f, 10.0f, 0.0f, 0.0f));
}

void UFrontierHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    AFrontierCharacter* Player = Cast<AFrontierCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player) return;

    if (StatusText && Player->GetHealthComponent())
    {
        const float Health = Player->GetHealthComponent()->GetHealth();
        const float MaxHealth = Player->GetHealthComponent()->GetMaximumHealth();
        StatusText->SetText(Health <= 0.0f
            ? FText::FromString(TEXT("OPERATOR DOWN - PRESS ENTER TO REDEPLOY"))
            : FText::FromString(FString::Printf(TEXT("OPERATION: FRONTIER  |  HEALTH %.0f / %.0f"), Health, MaxHealth)));
    }

    if (StaminaText)
    {
        const float Stamina = Player->GetStamina();
        const float MaxStamina = Player->GetMaximumStamina();
        StaminaText->SetText(FText::FromString(FString::Printf(
            TEXT("STAMINA %3.0f / %3.0f%s"), Stamina, MaxStamina,
            Player->IsSprinting() ? TEXT("  |  SPRINTING") : TEXT(""))));
    }

    if (ArmorText && Player->GetEquipmentComponent())
    {
        const FFrontierArmorState Helmet = Player->GetEquipmentComponent()->GetHelmet();
        const FFrontierArmorState Vest = Player->GetEquipmentComponent()->GetVest();
        FFrontierArmorDefinition HelmetDef, VestDef;
        const int32 HelmetClass = UFrontierEquipmentCatalog::FindArmor(Helmet.ItemId, HelmetDef) ? HelmetDef.ArmorClass : 0;
        const int32 VestClass = UFrontierEquipmentCatalog::FindArmor(Vest.ItemId, VestDef) ? VestDef.ArmorClass : 0;
        const FString HelmetStatus = Helmet.ItemId.IsNone() ? TEXT("NONE") : FString::Printf(TEXT("T%d %.0f / %.0f"), HelmetClass, Helmet.CurrentDurability, Helmet.MaximumDurability);
        const FString VestStatus = Vest.ItemId.IsNone() ? TEXT("NONE") : FString::Printf(TEXT("T%d %.0f / %.0f"), VestClass, Vest.CurrentDurability, Vest.MaximumDurability);
        ArmorText->SetText(FText::FromString(FString::Printf(TEXT("ARMOR  |  HELMET %s  |  VEST %s"), *HelmetStatus, *VestStatus)));
    }

    if (InjuryText && Player->GetHealthComponent())
    {
        const UFrontierHealthComponent* Health = Player->GetHealthComponent();
        const auto PartStatus = [Health](EFrontierBodyPart Part, const TCHAR* Label)
        {
            const float Severity = Health->GetInjurySeverity(Part);
            if (Severity < 1.0f) return FString();
            return FString::Printf(TEXT("%s %.0f"), Label, Severity);
        };
        FString Injuries;
        const TArray<TPair<EFrontierBodyPart, const TCHAR*>> Parts = {
            {EFrontierBodyPart::Head, TEXT("HEAD")}, {EFrontierBodyPart::Torso, TEXT("TORSO")},
            {EFrontierBodyPart::LeftArm, TEXT("L-ARM")}, {EFrontierBodyPart::RightArm, TEXT("R-ARM")},
            {EFrontierBodyPart::LeftLeg, TEXT("L-LEG")}, {EFrontierBodyPart::RightLeg, TEXT("R-LEG")}
        };
        for (const auto& Part : Parts)
        {
            const FString Status = PartStatus(Part.Key, Part.Value);
            if (!Status.IsEmpty()) Injuries += (Injuries.IsEmpty() ? TEXT("") : TEXT("  |  ")) + Status;
        }
        if (Health->HasBleeding()) Injuries += TEXT("  |  BLEEDING");
        if (Injuries.IsEmpty()) Injuries = TEXT("INJURIES: NONE");
        InjuryText->SetText(FText::FromString(TEXT("INJURY  |  ") + Injuries + TEXT("  |  [G] BANDAGE [V] SPLINT [B] SURGERY")));
    }

    if (AmmoText && Player->GetWeaponComponent())
    {
        AmmoText->SetText(FText::FromString(FString::Printf(TEXT("AMMO %d / %d  |  T%d PEN %d  |  %s"),
            Player->GetWeaponComponent()->GetMagazineAmmo(), Player->GetWeaponComponent()->GetReserveAmmo(),
            Player->GetWeaponComponent()->GetAmmoTier(), Player->GetWeaponComponent()->GetAmmoPenetration(),
            *Player->GetWeaponComponent()->GetCurrentAmmoId().ToString())));
    }

    if (AFrontierGameMode* GameMode = GetWorld()->GetAuthGameMode<AFrontierGameMode>())
    {
        if (GameMode->HasExtractionCompleted() && StatusText)
            StatusText->SetText(FText::FromString(TEXT("EXTRACTION COMPLETE - RAID SUCCESS")));
    }

    if (ContextText && Player->GetFirstPersonCameraComponent())
    {
        const FVector Start = Player->GetFirstPersonCameraComponent()->GetComponentLocation();
        const FVector End = Start + Player->GetFirstPersonCameraComponent()->GetForwardVector() * 250.0f;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(FrontierHUDContext), false, Player);
        bool bShowingPrompt = false;
        for (TActorIterator<AFrontierExtractionZone> It(GetWorld()); It; ++It)
        {
            if (It->IsExtractingActor(Player))
            {
                ContextText->SetText(FText::FromString(FString::Printf(
                    TEXT("EXTRACTION IN PROGRESS: %.0f SECONDS"), It->GetRemainingExtractionTime(Player))));
                bShowingPrompt = true;
                break;
            }
        }
        if (!bShowingPrompt)
        {
            const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
            ContextText->SetText(bHit && Cast<AFrontierLootContainer>(Hit.GetActor())
                ? FText::FromString(TEXT("[E] SEARCH CONTAINER")) : FText::GetEmpty());
        }
    }

    if (InventoryText && Player->GetInventoryComponent())
    {
        const TArray<FFrontierInventoryEntry> Items = Player->GetInventoryComponent()->GetItems();
        FString Summary = FString::Printf(TEXT("BAG %d / %d"),
            Player->GetInventoryComponent()->GetUsedSlots(), Player->GetInventoryComponent()->GetCapacity());
        int32 Displayed = 0;
        for (const FFrontierInventoryEntry& Item : Items)
        {
            if (Displayed >= 3) { Summary += TEXT("  ..."); break; }
            Summary += FString::Printf(TEXT("\n%s x%d"), *Item.ItemId.ToString(), Item.Quantity);
            ++Displayed;
        }
        InventoryText->SetText(FText::FromString(Summary));
    }
}