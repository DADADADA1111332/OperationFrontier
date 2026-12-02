#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FrontierEnemyCharacter.generated.h"

class UFrontierHealthComponent;

UCLASS()
class OPERATIONFRONTIER_API AFrontierEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AFrontierEnemyCharacter();

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void HandleDeath();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    TObjectPtr<UFrontierHealthComponent> HealthComponent;
};
