#include "FrontierGameInstance.h"
#include "FrontierGameUserSettings.h"
#include "FrontierEquipmentCatalog.h"

#include "FrontierSaveGame.h"
#include "Kismet/GameplayStatics.h"

const FString UFrontierGameInstance::SaveSlotName = TEXT("FrontierProfile");

void UFrontierGameInstance::Init()
{
    Super::Init();
    LoadProfile();
    if (UFrontierGameUserSettings* Settings = UFrontierGameUserSettings::GetFrontierSettings())
    {
        Settings->SetLanguageCulture(Settings->LanguageCulture);
    }
}

void UFrontierGameInstance::LoadProfile()
{
    if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
    {
        return;
    }

    UFrontierSaveGame* Save = Cast<UFrontierSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));
    if (Save)
    {
        StashItems = Save->StashItems;
        SuccessfulExtractions = FMath::Max(0, Save->SuccessfulExtractions);
        Credits = FMath::Max(0, Save->Credits);
    }
}


int32 UFrontierGameInstance::GetItemPrice(FName ItemId) const
{
    if (!IsKnownEconomyItem(ItemId)) return 0;
    const FString Id = ItemId.ToString();
    if (Id.StartsWith(TEXT("AR_")) || Id.StartsWith(TEXT("DMR_")) || Id.StartsWith(TEXT("SNIPER_")) || Id.StartsWith(TEXT("SHOTGUN_")) || Id.StartsWith(TEXT("LMG_"))) return 4200;
    if (Id.StartsWith(TEXT("SMG_")) || Id.StartsWith(TEXT("PISTOL_"))) return 2600;
    if (Id.StartsWith(TEXT("HELMET_")) || Id.StartsWith(TEXT("VEST_"))) return 1800;
    if (Id.StartsWith(TEXT("OPTIC_")) || Id.StartsWith(TEXT("MUZZLE_")) || Id.StartsWith(TEXT("GRIP_")) || Id.StartsWith(TEXT("STOCK_")) || Id.StartsWith(TEXT("MAG_")) || Id.StartsWith(TEXT("LIGHT_"))) return 900;
    if (Id.StartsWith(TEXT("AMMO_"))) return 180;
    if (Id == TEXT("SCRAP_METAL")) return 50;
    if (Id == TEXT("POLYMER")) return 45;
    if (Id == TEXT("ELECTRONICS")) return 90;
    if (Id == TEXT("CHEMICALS")) return 35;
    if (Id == TEXT("MEDKIT")) return 350;
    if (Id == TEXT("ARMOR_REPAIR_KIT") || Id == TEXT("HELMET_REPAIR_KIT")) return 300;
    if (Id == TEXT("BANDAGE")) return 90;
    if (Id == TEXT("SPLINT")) return 140;
    if (Id == TEXT("SURGERY_KIT")) return 650;
    return 0;
}

bool UFrontierGameInstance::IsKnownEconomyItem(FName ItemId) const
{
    if (ItemId.IsNone()) return false;
    FFrontierWeaponDefinition Weapon;
    if (UFrontierEquipmentCatalog::FindWeapon(ItemId, Weapon)) return true;
    FFrontierArmorDefinition Armor;
    if (UFrontierEquipmentCatalog::FindArmor(ItemId, Armor)) return true;
    for (const FFrontierAttachmentDefinition& Entry : UFrontierEquipmentCatalog::GetAttachments()) if (Entry.Id == ItemId) return true;
    for (const FFrontierAmmoDefinition& Entry : UFrontierEquipmentCatalog::GetAmmo()) if (Entry.Id == ItemId) return true;
    static const TSet<FName> UtilityItems = {
        FName(TEXT("SCRAP_METAL")), FName(TEXT("POLYMER")), FName(TEXT("ELECTRONICS")), FName(TEXT("CHEMICALS")),
        FName(TEXT("MEDKIT")), FName(TEXT("ARMOR_REPAIR_KIT")), FName(TEXT("HELMET_REPAIR_KIT")),
        FName(TEXT("BANDAGE")), FName(TEXT("SPLINT")), FName(TEXT("SURGERY_KIT"))
    };
    return UtilityItems.Contains(ItemId);
}

FText UFrontierGameInstance::GetItemDisplayName(FName ItemId) const
{
    FFrontierWeaponDefinition Weapon;
    if (UFrontierEquipmentCatalog::FindWeapon(ItemId, Weapon)) return Weapon.DisplayName;
    FFrontierArmorDefinition Armor;
    if (UFrontierEquipmentCatalog::FindArmor(ItemId, Armor)) return Armor.DisplayName;
    for (const FFrontierAttachmentDefinition& Entry : UFrontierEquipmentCatalog::GetAttachments()) if (Entry.Id == ItemId) return Entry.DisplayName;
    for (const FFrontierAmmoDefinition& Entry : UFrontierEquipmentCatalog::GetAmmo()) if (Entry.Id == ItemId) return Entry.DisplayName;
    static const TMap<FName, FText> Names = {
        {FName(TEXT("SCRAP_METAL")), FText::FromString(TEXT("Scrap Metal"))},
        {FName(TEXT("POLYMER")), FText::FromString(TEXT("Polymer"))},
        {FName(TEXT("ELECTRONICS")), FText::FromString(TEXT("Electronics"))},
        {FName(TEXT("CHEMICALS")), FText::FromString(TEXT("Chemicals"))},
        {FName(TEXT("MEDKIT")), FText::FromString(TEXT("Medical Kit"))},
        {FName(TEXT("ARMOR_REPAIR_KIT")), FText::FromString(TEXT("Armor Repair Kit"))},
        {FName(TEXT("HELMET_REPAIR_KIT")), FText::FromString(TEXT("Helmet Repair Kit"))},
        {FName(TEXT("BANDAGE")), FText::FromString(TEXT("Bandage"))},
        {FName(TEXT("SPLINT")), FText::FromString(TEXT("Splint"))},
        {FName(TEXT("SURGERY_KIT")), FText::FromString(TEXT("Surgery Kit"))}
    };
    if (const FText* Name = Names.Find(ItemId)) return *Name;
    return FText::FromName(ItemId);
}
FText UFrontierGameInstance::GetCraftingRecipeDescription(FName ItemId) const
{
    if (!IsKnownEconomyItem(ItemId)) return FText::FromString(TEXT("Unknown item."));
    const FString Id = ItemId.ToString();
    TArray<FString> Parts;
    int32 Output = 1;
    if (Id.StartsWith(TEXT("AMMO_")))
    {
        const bool bHeavy = Id == TEXT("AMMO_338_AP") || Id == TEXT("AMMO_12G_SLUG") || Id == TEXT("AMMO_12G_BUCK");
        Output = bHeavy ? 10 : 30;
        int32 Tier = 1;
        if (Id == TEXT("AMMO_556_AP") || Id == TEXT("AMMO_545_AP") || Id == TEXT("AMMO_65_MATCH") || Id == TEXT("AMMO_308_MATCH")) Tier = 4;
        else if (Id == TEXT("AMMO_762_AP")) Tier = 5;
        else if (Id == TEXT("AMMO_338_AP")) Tier = 6;
        else if (Id == TEXT("AMMO_9MM_AP") || Id == TEXT("AMMO_46_AP") || Id == TEXT("AMMO_57_FMJ")) Tier = 3;
        else if (Id == TEXT("AMMO_762_BALL") || Id == TEXT("AMMO_12G_SLUG")) Tier = 2;
        else if (Id == TEXT("AMMO_45_AP")) Tier = 2;
        if (Tier <= 2) { Parts.Add(FString::Printf(TEXT("Scrap Metal x%d"), bHeavy ? 3 : 2)); Parts.Add(FString::Printf(TEXT("Chemicals x%d"), bHeavy ? 4 : 3)); }
        else if (Tier <= 4) { Parts.Add(FString::Printf(TEXT("Scrap Metal x%d"), bHeavy ? 6 : 4)); Parts.Add(FString::Printf(TEXT("Chemicals x%d"), bHeavy ? 8 : 6)); Parts.Add(TEXT("Electronics x1")); }
        else { Parts.Add(TEXT("Scrap Metal x9")); Parts.Add(TEXT("Chemicals x12")); Parts.Add(TEXT("Electronics x2")); Parts.Add(TEXT("Polymer x2")); }
    }
    else if (Id.StartsWith(TEXT("AR_")) || Id.StartsWith(TEXT("DMR_")) || Id.StartsWith(TEXT("SNIPER_")) || Id.StartsWith(TEXT("SHOTGUN_")) || Id.StartsWith(TEXT("LMG_")) || Id.StartsWith(TEXT("SMG_")) || Id.StartsWith(TEXT("PISTOL_"))) { Parts = { TEXT("Scrap Metal x12"), TEXT("Polymer x6"), TEXT("Electronics x3") }; }
    else if (Id.StartsWith(TEXT("HELMET_")) || Id.StartsWith(TEXT("VEST_"))) { Parts = { TEXT("Scrap Metal x8"), TEXT("Polymer x10"), TEXT("Electronics x1") }; }
    else if (Id.StartsWith(TEXT("OPTIC_")) || Id.StartsWith(TEXT("MUZZLE_")) || Id.StartsWith(TEXT("GRIP_")) || Id.StartsWith(TEXT("STOCK_")) || Id.StartsWith(TEXT("MAG_")) || Id.StartsWith(TEXT("LIGHT_"))) { Parts = { TEXT("Scrap Metal x4"), TEXT("Polymer x3"), TEXT("Electronics x4") }; }
    else if (Id == TEXT("MEDKIT")) { Parts = { TEXT("Chemicals x4"), TEXT("Polymer x2") }; }
    else if (Id == TEXT("ARMOR_REPAIR_KIT") || Id == TEXT("HELMET_REPAIR_KIT")) { Parts = { TEXT("Scrap Metal x3"), TEXT("Polymer x3") }; }
    else if (Id == TEXT("BANDAGE")) { Parts = { TEXT("Chemicals x2"), TEXT("Polymer x1") }; }
    else if (Id == TEXT("SPLINT")) { Parts = { TEXT("Scrap Metal x2"), TEXT("Polymer x2") }; }
    else if (Id == TEXT("SURGERY_KIT")) { Parts = { TEXT("Chemicals x6"), TEXT("Polymer x4"), TEXT("Electronics x1") }; }
    else return FText::FromString(TEXT("Raw material / not craftable."));
    return FText::FromString(FString::Printf(TEXT("Output: %d per batch | Materials: %s"), Output, *FString::Join(Parts, TEXT(", "))));
}
bool UFrontierGameInstance::AddCredits(int32 Amount)
{
    if (Amount <= 0) return false;
    // Widen before addition so a large reward cannot overflow signed int32.
    Credits = static_cast<int32>(FMath::Clamp<int64>(static_cast<int64>(Credits) + static_cast<int64>(Amount), 0LL, 2000000000LL));
    return SaveProfile();
}

bool UFrontierGameInstance::BuyItem(FName ItemId, int32 Quantity)
{
    const int32 UnitPrice = GetItemPrice(ItemId);
    if (!IsKnownEconomyItem(ItemId) || UnitPrice <= 0 || Quantity <= 0 || Quantity > 999) return false;
    const int64 TotalCost = static_cast<int64>(UnitPrice) * static_cast<int64>(Quantity);
    if (TotalCost > static_cast<int64>(Credits)) return false;
    const TArray<FFrontierInventoryEntry> Previous = StashItems;
    const int32 PreviousCredits = Credits;
    FFrontierInventoryEntry Purchased; Purchased.ItemId = ItemId; Purchased.Quantity = Quantity; Purchased.MaxStack = 30;
    int32 Remaining = Quantity;
    for (FFrontierInventoryEntry& Entry : StashItems)
    {
        if (Entry.ItemId != ItemId || Entry.Quantity >= Entry.MaxStack) continue;
        const int32 Added = FMath::Min(Remaining, Entry.MaxStack - Entry.Quantity); Entry.Quantity += Added; Remaining -= Added;
        if (Remaining <= 0) break;
    }
    while (Remaining > 0) { FFrontierInventoryEntry NewEntry = Purchased; NewEntry.Quantity = FMath::Min(Remaining, NewEntry.MaxStack); Remaining -= NewEntry.Quantity; StashItems.Add(NewEntry); }
    Credits -= static_cast<int32>(TotalCost);
    if (SaveProfile()) return true;
    StashItems = Previous; Credits = PreviousCredits; return false;
}

bool UFrontierGameInstance::CraftItem(FName ItemId, int32 Quantity)
{
    if (!IsKnownEconomyItem(ItemId) || Quantity <= 0 || Quantity > 99 || GetItemPrice(ItemId) <= 0) return false;

    TArray<FFrontierInventoryEntry> Costs;
    auto Cost = [&Costs](const TCHAR* Id, int32 Count)
    {
        FFrontierInventoryEntry E;
        E.ItemId = FName(Id);
        E.Quantity = Count;
        E.MaxStack = 99;
        Costs.Add(E);
    };

    const FString Id = ItemId.ToString();
    int32 OutputQuantity = Quantity;
    int32 OutputMaxStack = 30;

    // Ammunition is manufactured in practical batches: 30 rounds, or 10 shells/heavy rounds.
    if (Id.StartsWith(TEXT("AMMO_")))
    {
        const bool bHeavyOrShotgun = Id == TEXT("AMMO_338_AP") || Id == TEXT("AMMO_12G_SLUG") || Id == TEXT("AMMO_12G_BUCK");
        const int32 BatchSize = bHeavyOrShotgun ? 10 : 30;
        OutputQuantity = Quantity * BatchSize;
        OutputMaxStack = 120;

        int32 Tier = 1;
        if (Id == TEXT("AMMO_556_AP") || Id == TEXT("AMMO_545_AP") || Id == TEXT("AMMO_65_MATCH") || Id == TEXT("AMMO_308_MATCH")) Tier = 4;
        else if (Id == TEXT("AMMO_762_AP")) Tier = 5;
        else if (Id == TEXT("AMMO_338_AP")) Tier = 6;
        else if (Id == TEXT("AMMO_9MM_AP") || Id == TEXT("AMMO_46_AP") || Id == TEXT("AMMO_57_FMJ")) Tier = 3;
        else if (Id == TEXT("AMMO_762_BALL") || Id == TEXT("AMMO_12G_SLUG")) Tier = 2;
        else if (Id == TEXT("AMMO_45_AP")) Tier = 2;

        if (Tier <= 2)
        {
            Cost(TEXT("SCRAP_METAL"), bHeavyOrShotgun ? 3 : 2);
            Cost(TEXT("CHEMICALS"), bHeavyOrShotgun ? 4 : 3);
        }
        else if (Tier <= 4)
        {
            Cost(TEXT("SCRAP_METAL"), bHeavyOrShotgun ? 6 : 4);
            Cost(TEXT("CHEMICALS"), bHeavyOrShotgun ? 8 : 6);
            Cost(TEXT("ELECTRONICS"), 1);
        }
        else
        {
            Cost(TEXT("SCRAP_METAL"), 9);
            Cost(TEXT("CHEMICALS"), 12);
            Cost(TEXT("ELECTRONICS"), 2);
            Cost(TEXT("POLYMER"), 2);
        }
    }
    else if (Id.StartsWith(TEXT("AR_")) || Id.StartsWith(TEXT("DMR_")) || Id.StartsWith(TEXT("SNIPER_")) || Id.StartsWith(TEXT("SHOTGUN_")) || Id.StartsWith(TEXT("LMG_")) || Id.StartsWith(TEXT("SMG_")) || Id.StartsWith(TEXT("PISTOL_")))
    {
        Cost(TEXT("SCRAP_METAL"), 12); Cost(TEXT("POLYMER"), 6); Cost(TEXT("ELECTRONICS"), 3);
    }
    else if (Id.StartsWith(TEXT("HELMET_")) || Id.StartsWith(TEXT("VEST_")))
    {
        Cost(TEXT("SCRAP_METAL"), 8); Cost(TEXT("POLYMER"), 10); Cost(TEXT("ELECTRONICS"), 1);
    }
    else if (Id.StartsWith(TEXT("OPTIC_")) || Id.StartsWith(TEXT("MUZZLE_")) || Id.StartsWith(TEXT("GRIP_")) || Id.StartsWith(TEXT("STOCK_")) || Id.StartsWith(TEXT("MAG_")) || Id.StartsWith(TEXT("LIGHT_")))
    {
        Cost(TEXT("SCRAP_METAL"), 4); Cost(TEXT("POLYMER"), 3); Cost(TEXT("ELECTRONICS"), 4);
    }
    else if (Id == TEXT("MEDKIT"))
    {
        Cost(TEXT("CHEMICALS"), 4); Cost(TEXT("POLYMER"), 2);
    }
    else if (Id == TEXT("ARMOR_REPAIR_KIT") || Id == TEXT("HELMET_REPAIR_KIT"))
    {
        Cost(TEXT("SCRAP_METAL"), 3); Cost(TEXT("POLYMER"), 3);
    }
    else if (Id == TEXT("BANDAGE"))
    {
        Cost(TEXT("CHEMICALS"), 2); Cost(TEXT("POLYMER"), 1);
    }
    else if (Id == TEXT("SPLINT"))
    {
        Cost(TEXT("SCRAP_METAL"), 2); Cost(TEXT("POLYMER"), 2);
    }
    else if (Id == TEXT("SURGERY_KIT"))
    {
        Cost(TEXT("CHEMICALS"), 6); Cost(TEXT("POLYMER"), 4); Cost(TEXT("ELECTRONICS"), 1);
    }
    else return false;

    auto CountStash = [this](FName SearchId)
    {
        int32 Total = 0;
        for (const FFrontierInventoryEntry& Entry : StashItems)
            if (Entry.ItemId == SearchId) Total += Entry.Quantity;
        return Total;
    };

    for (const FFrontierInventoryEntry& E : Costs)
        if (CountStash(E.ItemId) < E.Quantity * Quantity) return false;

    const TArray<FFrontierInventoryEntry> Previous = StashItems;
    for (const FFrontierInventoryEntry& E : Costs)
    {
        int32 LeftToConsume = E.Quantity * Quantity;
        for (int32 i = StashItems.Num() - 1; i >= 0 && LeftToConsume > 0; --i)
        {
            if (StashItems[i].ItemId != E.ItemId) continue;
            const int32 Removed = FMath::Min(LeftToConsume, StashItems[i].Quantity);
            StashItems[i].Quantity -= Removed;
            LeftToConsume -= Removed;
            if (StashItems[i].Quantity <= 0) StashItems.RemoveAt(i);
        }
    }

    FFrontierInventoryEntry Output;
    Output.ItemId = ItemId;
    Output.Quantity = OutputQuantity;
    Output.MaxStack = OutputMaxStack;
    int32 RemainingOutput = OutputQuantity;
    for (FFrontierInventoryEntry& Entry : StashItems)
    {
        if (Entry.ItemId != ItemId || Entry.Quantity >= Entry.MaxStack) continue;
        const int32 Added = FMath::Min(RemainingOutput, Entry.MaxStack - Entry.Quantity);
        Entry.Quantity += Added;
        RemainingOutput -= Added;
        if (RemainingOutput <= 0) break;
    }
    while (RemainingOutput > 0)
    {
        FFrontierInventoryEntry NewEntry = Output;
        NewEntry.Quantity = FMath::Min(RemainingOutput, OutputMaxStack);
        RemainingOutput -= NewEntry.Quantity;
        StashItems.Add(NewEntry);
    }

    if (SaveProfile()) return true;
    StashItems = Previous;
    return false;
}

void UFrontierGameInstance::DepositItems(const TArray<FFrontierInventoryEntry>& Items)
{
    for (const FFrontierInventoryEntry& Incoming : Items)
    {
        if (Incoming.ItemId.IsNone() || Incoming.Quantity <= 0)
        {
            continue;
        }

        int32 Remaining = Incoming.Quantity;
        for (FFrontierInventoryEntry& Existing : StashItems)
        {
            if (Existing.ItemId != Incoming.ItemId || Existing.Quantity >= Existing.MaxStack)
            {
                continue;
            }

            const int32 Added = FMath::Min(Remaining, Existing.MaxStack - Existing.Quantity);
            Existing.Quantity += Added;
            Remaining -= Added;
            if (Remaining <= 0)
            {
                break;
            }
        }

        while (Remaining > 0)
        {
            FFrontierInventoryEntry NewEntry = Incoming;
            NewEntry.MaxStack = FMath::Max(1, Incoming.MaxStack);
            NewEntry.Quantity = FMath::Min(Remaining, NewEntry.MaxStack);
            Remaining -= NewEntry.Quantity;
            StashItems.Add(NewEntry);
        }
    }
}

void UFrontierGameInstance::RegisterSuccessfulExtraction()
{
    ++SuccessfulExtractions;
}

bool UFrontierGameInstance::SaveProfile()
{
    UFrontierSaveGame* Save = Cast<UFrontierSaveGame>(UGameplayStatics::CreateSaveGameObject(UFrontierSaveGame::StaticClass()));
    if (!Save)
    {
        return false;
    }

    Save->StashItems = StashItems;
    Save->SuccessfulExtractions = SuccessfulExtractions;
    Save->Credits = Credits;
    return UGameplayStatics::SaveGameToSlot(Save, SaveSlotName, 0);
}

bool UFrontierGameInstance::CommitExtraction(const TArray<FFrontierInventoryEntry>& Items)
{
    const TArray<FFrontierInventoryEntry> PreviousStash = StashItems;
    const int32 PreviousExtractionCount = SuccessfulExtractions;

    DepositItems(Items);
    RegisterSuccessfulExtraction();

    if (SaveProfile())
    {
        return true;
    }

    StashItems = PreviousStash;
    SuccessfulExtractions = PreviousExtractionCount;
    return false;
}
