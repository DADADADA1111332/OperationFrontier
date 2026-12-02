#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FrontierInventoryComponent.h"
#include "FrontierGameInstance.generated.h"

UCLASS()
class OPERATIONFRONTIER_API UFrontierGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Init() override;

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

    static const FString SaveSlotName;
};
