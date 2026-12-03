#include "FrontierPlayerState.h"

#include "Net/UnrealNetwork.h"

void AFrontierPlayerState::SetSquadIndex(int32 NewSquadIndex)
{
    if (!HasAuthority() || NewSquadIndex < 0)
    {
        return;
    }

    SquadIndex = NewSquadIndex;
}

void AFrontierPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFrontierPlayerState, SquadIndex);
}
