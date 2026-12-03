#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "FrontierPlayerState.generated.h"

/**
 * Replicated per-player squad identity.
 *
 * The authoritative GameMode assigns this value on the server when a player
 * joins. Squad indices are zero-based and each squad is limited to three
 * players by the assignment policy.
 */
UCLASS()
class OPERATIONFRONTIER_API AFrontierPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category="Squad")
    int32 GetSquadIndex() const { return SquadIndex; }

    UFUNCTION(BlueprintPure, Category="Squad")
    bool HasSquadAssignment() const { return SquadIndex != INDEX_NONE; }

    /** Server-only assignment; replicated automatically to clients. */
    void SetSquadIndex(int32 NewSquadIndex);

protected:
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Squad")
    int32 SquadIndex = INDEX_NONE;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
