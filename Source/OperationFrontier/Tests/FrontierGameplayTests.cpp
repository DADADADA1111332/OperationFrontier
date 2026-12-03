#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "../FrontierInventoryComponent.h"
#include "../FrontierHealthComponent.h"
#include "../FrontierEquipmentCatalog.h"
#include "../FrontierEquipmentComponent.h"
#include "../FrontierGameInstance.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FFrontierInventoryStackingTest,
    "OperationFrontier.Inventory.StackingAndRemoval",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FFrontierInventoryStackingTest::RunTest(const FString& Parameters)
{
    UFrontierInventoryComponent* Inventory = NewObject<UFrontierInventoryComponent>();
    TestNotNull(TEXT("Inventory component is created"), Inventory);
    if (!Inventory)
    {
        return false;
    }

    const int32 NotAdded = Inventory->AddItem(TEXT("Bandage"), 5, 2);
    TestEqual(TEXT("All items fit"), NotAdded, 0);
    TestEqual(TEXT("Three stacks are created for five items at max stack two"), Inventory->GetUsedSlots(), 3);
    TestEqual(TEXT("Total quantity is preserved"), Inventory->GetItemCount(TEXT("Bandage")), 5);
    TestTrue(TEXT("Removing an existing quantity succeeds"), Inventory->RemoveItem(TEXT("Bandage"), 3));
    TestEqual(TEXT("Remaining quantity is correct"), Inventory->GetItemCount(TEXT("Bandage")), 2);
    TestFalse(TEXT("Removing more than owned fails"), Inventory->RemoveItem(TEXT("Bandage"), 3));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FFrontierHealthDamageTest,
    "OperationFrontier.Health.DamageAndDeath",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FFrontierHealthDamageTest::RunTest(const FString& Parameters)
{
    UFrontierHealthComponent* Health = NewObject<UFrontierHealthComponent>();
    TestNotNull(TEXT("Health component is created"), Health);
    if (!Health)
    {
        return false;
    }

    TestEqual(TEXT("Initial health is full"), Health->GetHealth(), 100.0f);
    TestEqual(TEXT("Damage is applied"), Health->ApplyDamage(35.0f), 35.0f);
    TestEqual(TEXT("Health is reduced"), Health->GetHealth(), 65.0f);
    TestEqual(TEXT("Healing restores health"), Health->Heal(10.0f), 10.0f);
    TestEqual(TEXT("Health is restored"), Health->GetHealth(), 75.0f);
    TestEqual(TEXT("Lethal damage is clamped"), Health->ApplyDamage(500.0f), 75.0f);
    TestFalse(TEXT("Zero health is not alive"), Health->IsAlive());
    TestEqual(TEXT("Damage to a dead component has no effect"), Health->ApplyDamage(10.0f), 0.0f);
    return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FFrontierEquipmentCatalogTest,
    "OperationFrontier.Equipment.CatalogAndArmor",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FFrontierEquipmentCatalogTest::RunTest(const FString& Parameters)
{
    const TArray<FFrontierWeaponDefinition> Weapons = UFrontierEquipmentCatalog::GetWeapons();
    const TArray<FFrontierArmorDefinition> Armor = UFrontierEquipmentCatalog::GetArmor();
    const TArray<FFrontierAmmoDefinition> Ammo = UFrontierEquipmentCatalog::GetAmmo();
    const TArray<FFrontierAttachmentDefinition> Attachments = UFrontierEquipmentCatalog::GetAttachments();
    TestTrue(TEXT("Weapon catalog is populated"), Weapons.Num() >= 15);
    TestTrue(TEXT("Armor catalog is populated"), Armor.Num() >= 10);
    TestTrue(TEXT("Ammo catalog is populated"), Ammo.Num() >= 12);
    TestTrue(TEXT("Attachment catalog is populated"), Attachments.Num() >= 6);

    UFrontierEquipmentComponent* Equipment = NewObject<UFrontierEquipmentComponent>();
    TestNotNull(TEXT("Equipment component is created"), Equipment);
    if (!Equipment) return false;

    TestTrue(TEXT("A valid vest can be equipped"), Equipment->EquipArmor(FName(TEXT("VEST_TACTICAL"))));
    const float RemainingDamage = Equipment->ApplyArmorMitigation(50.0f, 0, false);
    TestTrue(TEXT("Armor reduces incoming ballistic damage"), RemainingDamage > 0.0f && RemainingDamage < 50.0f);
    TestTrue(TEXT("Vest durability is consumed"), Equipment->GetVest().CurrentDurability < Equipment->GetVest().MaximumDurability);
    TestFalse(TEXT("Unknown armor cannot be equipped"), Equipment->EquipArmor(FName(TEXT("VEST_UNKNOWN"))));
    TestTrue(TEXT("Backpack grants inventory slots"), Equipment->EquipGear(EFrontierGearSlot::Backpack, FName(TEXT("BAG_FIELD"))));
    TestEqual(TEXT("Field backpack grants twelve slots"), Equipment->GetInventoryBonusSlots(), 12);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FFrontierBodyInjuryTest,
    "OperationFrontier.Health.BodyInjuryAndMedicalTreatment",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FFrontierBodyInjuryTest::RunTest(const FString& Parameters)
{
    UFrontierHealthComponent* Health = NewObject<UFrontierHealthComponent>();
    TestNotNull(TEXT("Health component is created"), Health);
    if (!Health) return false;

    Health->ApplyBallisticDamage(40.0f, 0, false, FName(TEXT("upperarm_l")));
    TestTrue(TEXT("Left arm bone hit creates arm injury"),
        Health->GetInjurySeverity(EFrontierBodyPart::LeftArm) > 0.0f);
    TestTrue(TEXT("Arm injury increases aiming penalty"), Health->GetAimPenalty() > 0.0f);
    TestTrue(TEXT("Severe arm injury causes bleeding"), Health->HasBleeding());
    TestTrue(TEXT("Bandage stops bleeding"), Health->TreatWithBandage());
    TestFalse(TEXT("Bleeding flag clears after bandage"), Health->HasBleeding());

    Health->ApplyBallisticDamage(50.0f, 0, false, FName(TEXT("thigh_r")));
    TestTrue(TEXT("Right leg bone hit creates leg injury"),
        Health->GetInjurySeverity(EFrontierBodyPart::RightLeg) > 0.0f);
    TestTrue(TEXT("Leg injury reduces movement speed"), Health->GetMovementPenalty() > 0.0f);
    const float BeforeSplint = Health->GetInjurySeverity(EFrontierBodyPart::RightLeg);
    TestTrue(TEXT("Splint treats limb injuries"), Health->TreatWithSplint());
    TestTrue(TEXT("Splint reduces leg injury severity"),
        Health->GetInjurySeverity(EFrontierBodyPart::RightLeg) < BeforeSplint);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FFrontierEconomyCatalogTest,
    "OperationFrontier.Economy.CatalogValidationAndRecipes",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FFrontierEconomyCatalogTest::RunTest(const FString& Parameters)
{
    UFrontierGameInstance* Profile = NewObject<UFrontierGameInstance>();
    TestNotNull(TEXT("Game instance economy object is created"), Profile);
    if (!Profile) return false;

    const FName WeaponId(TEXT("AR_RANGER"));
    const FName ArmorId(TEXT("VEST_TACTICAL"));
    const FName AmmoId(TEXT("AMMO_556_BALL"));
    const FName AttachmentId(TEXT("OPTIC_RED_DOT"));
    TestTrue(TEXT("Catalog weapon is a valid economy item"), Profile->IsKnownEconomyItem(WeaponId));
    TestTrue(TEXT("Catalog armor is a valid economy item"), Profile->IsKnownEconomyItem(ArmorId));
    TestTrue(TEXT("Catalog ammunition is a valid economy item"), Profile->IsKnownEconomyItem(AmmoId));
    TestTrue(TEXT("Catalog attachment is a valid economy item"), Profile->IsKnownEconomyItem(AttachmentId));
    TestTrue(TEXT("Raw crafting material is a valid economy item"), Profile->IsKnownEconomyItem(FName(TEXT("SCRAP_METAL"))));
    TestFalse(TEXT("Unknown item is rejected"), Profile->IsKnownEconomyItem(FName(TEXT("ITEM_DOES_NOT_EXIST"))));
    TestTrue(TEXT("Known weapon has a purchase price"), Profile->GetItemPrice(WeaponId) > 0);
    TestEqual(TEXT("Unknown item has no purchase price"), Profile->GetItemPrice(FName(TEXT("ITEM_DOES_NOT_EXIST"))), 0);
    TestTrue(TEXT("Standard ammunition recipe describes a 30-round batch"),
        Profile->GetCraftingRecipeDescription(AmmoId).ToString().Contains(TEXT("Output: 30")));
    TestTrue(TEXT("Raw materials are not craftable"),
        Profile->GetCraftingRecipeDescription(FName(TEXT("SCRAP_METAL"))).ToString().Contains(TEXT("not craftable")));
    return true;
}

#endif
