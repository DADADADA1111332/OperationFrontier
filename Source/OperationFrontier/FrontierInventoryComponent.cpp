#include "FrontierInventoryComponent.h"
#include "Net/UnrealNetwork.h"

UFrontierInventoryComponent::UFrontierInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

int32 UFrontierInventoryComponent::AddItem(FName ItemId, int32 Quantity, int32 MaxStack)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return FMath::Max(0, Quantity);
    if (ItemId.IsNone() || Quantity <= 0 || MaxStack <= 0)
    {
        return Quantity > 0 ? Quantity : 0;
    }

    int32 Remaining = Quantity;
    const int32 SafeMaxStack = FMath::Max(1, MaxStack);

    for (FFrontierInventoryEntry& Entry : Items)
    {
        if (Entry.ItemId != ItemId || Entry.Quantity >= Entry.MaxStack)
        {
            continue;
        }

        const int32 Added = FMath::Min(Remaining, Entry.MaxStack - Entry.Quantity);
        Entry.Quantity += Added;
        Remaining -= Added;

        if (Remaining == 0)
        {
            return 0;
        }
    }

    while (Remaining > 0 && Items.Num() < GetCapacity())
    {
        FFrontierInventoryEntry NewEntry;
        NewEntry.ItemId = ItemId;
        NewEntry.MaxStack = SafeMaxStack;
        NewEntry.Quantity = FMath::Min(Remaining, SafeMaxStack);
        Remaining -= NewEntry.Quantity;
        Items.Add(NewEntry);
    }

    return Remaining;
}

bool UFrontierInventoryComponent::RemoveItem(FName ItemId, int32 Quantity)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return false;
    if (ItemId.IsNone() || Quantity <= 0 || GetItemCount(ItemId) < Quantity)
    {
        return false;
    }

    int32 Remaining = Quantity;
    for (int32 Index = Items.Num() - 1; Index >= 0 && Remaining > 0; --Index)
    {
        FFrontierInventoryEntry& Entry = Items[Index];
        if (Entry.ItemId != ItemId)
        {
            continue;
        }

        const int32 Removed = FMath::Min(Remaining, Entry.Quantity);
        Entry.Quantity -= Removed;
        Remaining -= Removed;

        if (Entry.Quantity <= 0)
        {
            Items.RemoveAt(Index);
        }
    }

    return Remaining == 0;
}

int32 UFrontierInventoryComponent::GetItemCount(FName ItemId) const
{
    int32 Total = 0;
    for (const FFrontierInventoryEntry& Entry : Items)
    {
        if (Entry.ItemId == ItemId)
        {
            Total += Entry.Quantity;
        }
    }
    return Total;
}

void UFrontierInventoryComponent::SetBonusCapacity(int32 NewBonusCapacity)
{
    if (!GetOwner() || GetOwner()->HasAuthority()) BonusCapacity = FMath::Max(0, NewBonusCapacity);
}

void UFrontierInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UFrontierInventoryComponent, BonusCapacity);
    DOREPLIFETIME(UFrontierInventoryComponent, Items);
}

void UFrontierInventoryComponent::ClearInventory()
{
    if (GetOwner() && !GetOwner()->HasAuthority()) return;
    Items.Empty();
}
