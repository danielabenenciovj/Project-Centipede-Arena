#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "HumanCentipedeGameState.generated.h"

UENUM(BlueprintType)
enum class EMatchState : uint8
{
	Waiting,
	Playing,
	Finished
};

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedeGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AHumanCentipedeGameState();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Match")
	int32 MatchTimeRemaining;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	EMatchState CurrentMatchState;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	int32 GlobalHighestScore;
};