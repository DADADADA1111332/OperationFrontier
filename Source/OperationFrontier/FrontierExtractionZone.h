#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "FrontierExtractionZone.generated.h"

class UBoxComponent;
class USceneComponent;
class UPrimitiveComponent;
class AFrontierCharacter;

UCLASS()
class OPERATIONFRONTIER_API AFrontierExtractionZone : public AActor
{
    GENERATED_BODY()

public:
    AFrontierExtractionZone();

    UFUNCTION(BlueprintPure, Category="Extraction")
    bool IsExtractingActor(const AActor* Actor) const;

    UFUNCTION(BlueprintPure, Category="Extraction")
    float GetRemainingExtractionTime(const AActor* Actor) const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Extraction")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Extraction")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Extraction", meta=(ClampMin="1.0"))
    float ExtractionDuration = 10.0f;

private:
    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    void FinishExtraction(TWeakObjectPtr<AActor> ExtractingActor);

    TMap<TWeakObjectPtr<AActor>, FTimerHandle> ExtractionTimers;
};
