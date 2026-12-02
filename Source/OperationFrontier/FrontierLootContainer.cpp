#include "FrontierLootContainer.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "FrontierInventoryComponent.h"

AFrontierLootContainer::AFrontierLootContainer()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    InteractionArea = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionArea"));
    InteractionArea->SetupAttachment(SceneRoot);
    InteractionArea->SetBoxExtent(FVector(120.0f, 120.0f, 100.0f));
    InteractionArea->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionArea->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionArea->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    InteractionArea->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

bool AFrontierLootContainer::TryLoot(AActor* LootingActor)
{
    if (!IsValid(LootingActor) || ItemId.IsNone() || RemainingQuantity <= 0)
    {
        return false;
    }

    UFrontierInventoryComponent* Inventory = LootingActor->FindComponentByClass<UFrontierInventoryComponent>();
    if (!Inventory)
    {
        return false;
    }

    const int32 NotAdded = Inventory->AddItem(ItemId, RemainingQuantity, MaxStack);
    const int32 Added = RemainingQuantity - NotAdded;
    RemainingQuantity = NotAdded;
    return Added > 0;
}
