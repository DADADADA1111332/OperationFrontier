#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FrontierLootContainer.generated.h"

class UBoxComponent;
class USceneComponent;

UCLASS()
class OPERATIONFRONTIER_API AFrontierLootContainer : public AActor
{
    GENERATED_BODY()

public:
    AFrontierLootContainer();

    UFUNCTION(BlueprintCallable, Category="Loot")
    bool TryLoot(AActor* LootingActor);

    UFUNCTION(BlueprintPure, Category="Loot")
    int32 GetRemainingQuantity() const { return RemainingQuantity; }

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Loot")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Loot")
    TObjectPtr<UBoxComponent> InteractionArea;

    UPROPERTY(EditInstanceOnly, Replicated, BlueprintReadOnly, Category="Loot")
    FName ItemId = FName(TEXT("SCRAP_METAL"));

    UPROPERTY(EditInstanceOnly, Replicated, BlueprintReadOnly, Category="Loot", meta=(ClampMin="1"))
    int32 RemainingQuantity = 4;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Loot", meta=(ClampMin="1"))
    int32 MaxStack = 10;
};
