#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FrontierInventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FFrontierInventoryEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
    FName ItemId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory", meta=(ClampMin="1"))
    int32 Quantity = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory", meta=(ClampMin="1"))
    int32 MaxStack = 1;
};

UCLASS(ClassGroup=(Frontier), meta=(BlueprintSpawnableComponent))
class OPERATIONFRONTIER_API UFrontierInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFrontierInventoryComponent();

    UFUNCTION(BlueprintCallable, Category="Inventory")
    int32 AddItem(FName ItemId, int32 Quantity, int32 MaxStack = 1);

    UFUNCTION(BlueprintCallable, Category="Inventory")
    bool RemoveItem(FName ItemId, int32 Quantity);

    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetItemCount(FName ItemId) const;

    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetUsedSlots() const { return Items.Num(); }

    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetCapacity() const { return SlotCapacity + BonusCapacity; }

    UFUNCTION(BlueprintCallable, Category="Inventory")
    void SetBonusCapacity(int32 NewBonusCapacity);

    UFUNCTION(BlueprintPure, Category="Inventory")
    TArray<FFrontierInventoryEntry> GetItems() const { return Items; }

    UFUNCTION(BlueprintCallable, Category="Inventory")
    void ClearInventory();

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Inventory", meta=(ClampMin="1"))
    int32 SlotCapacity = 24;

    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Inventory")
    int32 BonusCapacity = 0;

    UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Inventory")
    TArray<FFrontierInventoryEntry> Items;
};
