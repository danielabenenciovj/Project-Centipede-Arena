#include "HumanCentipedePlayerState.h"
#include "UI/HumanCentipedeGameOverWidget.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

AHumanCentipedePlayerState::AHumanCentipedePlayerState()
{
	Kills = 0;
	Deaths = 0;
	TrailLength = 300.0f;
	ItemsUsed = 0;
	SelectedColorType = EPlayerColorType::None;
}

void AHumanCentipedePlayerState::BeginPlay()
{
	Super::BeginPlay();
}

void AHumanCentipedePlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AHumanCentipedePlayerState, Kills);
	DOREPLIFETIME(AHumanCentipedePlayerState, Deaths);
	DOREPLIFETIME(AHumanCentipedePlayerState, TrailLength);
	DOREPLIFETIME(AHumanCentipedePlayerState, ItemsUsed);
	DOREPLIFETIME(AHumanCentipedePlayerState, SelectedColorType);
}

FLinearColor AHumanCentipedePlayerState::GetPlayerLinearColor() const
{
	switch (SelectedColorType)
	{
	case EPlayerColorType::Red:
		return FLinearColor::Red;
	case EPlayerColorType::Blue:
		return FLinearColor::Blue;
	case EPlayerColorType::Green:
		return FLinearColor::Green;
	case EPlayerColorType::Yellow:
		return FLinearColor::Yellow;
	default:
		return FLinearColor::White;
	}
}
