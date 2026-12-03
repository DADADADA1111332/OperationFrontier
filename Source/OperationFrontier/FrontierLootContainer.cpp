#include "FrontierLootContainer.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "FrontierInventoryComponent.h"
#include "Net/UnrealNetwork.h"

AFrontierLootContainer::AFrontierLootContainer()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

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

void AFrontierLootContainer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFrontierLootContainer, ItemId);
    DOREPLIFETIME(AFrontierLootContainer, RemainingQuantity);
}

bool AFrontierLootContainer::TryLoot(AActor* LootingActor)
{
    if (!HasAuthority()) return false;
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
