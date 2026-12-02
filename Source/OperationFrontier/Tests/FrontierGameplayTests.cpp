#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "../FrontierInventoryComponent.h"
#include "../FrontierHealthComponent.h"
#include "../FrontierEquipmentCatalog.h"
#include "../FrontierEquipmentComponent.h"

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

#endif
