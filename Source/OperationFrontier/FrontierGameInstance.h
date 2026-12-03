#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FrontierInventoryComponent.h"
#include "FrontierEquipmentCatalog.h"
#include "FrontierGameInstance.generated.h"

UCLASS()
class OPERATIONFRONTIER_API UFrontierGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Init() override;

    UFUNCTION(BlueprintPure, Category="Economy") int32 GetCredits() const { return Credits; }
    UFUNCTION(BlueprintCallable, Category="Economy") bool BuyItem(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintCallable, Category="Crafting") bool CraftItem(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintPure, Category="Economy") int32 GetItemPrice(FName ItemId) const;
    UFUNCTION(BlueprintPure, Category="Economy") bool IsKnownEconomyItem(FName ItemId) const;
    UFUNCTION(BlueprintPure, Category="Economy") FText GetItemDisplayName(FName ItemId) const;
    UFUNCTION(BlueprintPure, Category="Crafting") FText GetCraftingRecipeDescription(FName ItemId) const;
    UFUNCTION(BlueprintCallable, Category="Economy") bool AddCredits(int32 Amount);

    UFUNCTION(BlueprintCallable, Category="Stash")
    void DepositItems(const TArray<FFrontierInventoryEntry>& Items);

    UFUNCTION(BlueprintCallable, Category="Stash")
    void RegisterSuccessfulExtraction();

    UFUNCTION(BlueprintCallable, Category="Stash")
    bool CommitExtraction(const TArray<FFrontierInventoryEntry>& Items);

    UFUNCTION(BlueprintCallable, Category="Save")
    bool SaveProfile();

    UFUNCTION(BlueprintPure, Category="Stash")
    TArray<FFrontierInventoryEntry> GetStashItems() const { return StashItems; }

    UFUNCTION(BlueprintPure, Category="Stash")
    int32 GetSuccessfulExtractions() const { return SuccessfulExtractions; }

private:
    void LoadProfile();

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Stash", meta=(AllowPrivateAccess="true"))
    TArray<FFrontierInventoryEntry> StashItems;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Stash", meta=(AllowPrivateAccess="true"))
    int32 SuccessfulExtractions = 0;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Economy", meta=(AllowPrivateAccess="true"))
    int32 Credits = 5000;

    static const FString SaveSlotName;
};
