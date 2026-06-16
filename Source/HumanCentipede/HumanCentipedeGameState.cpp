#include "HumanCentipedeGameState.h"
#include "Net/UnrealNetwork.h"

AHumanCentipedeGameState::AHumanCentipedeGameState()
{
	MatchTimeRemaining = 180;
	CurrentMatchState = EMatchState::Playing;
	GlobalHighestScore = 0;
	bReplicates = true;
}

void AHumanCentipedeGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AHumanCentipedeGameState, MatchTimeRemaining);
	DOREPLIFETIME(AHumanCentipedeGameState, CurrentMatchState);
	DOREPLIFETIME(AHumanCentipedeGameState, GlobalHighestScore);
}