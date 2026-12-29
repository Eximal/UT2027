#include "UT2027PlayerState.h"
#include "Net/UnrealNetwork.h"

void AUT2027PlayerState::AddKill() { ++Kills; }
void AUT2027PlayerState::AddDeath() { ++Deaths; }

void AUT2027PlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AUT2027PlayerState, Kills);
    DOREPLIFETIME(AUT2027PlayerState, Deaths);
}
