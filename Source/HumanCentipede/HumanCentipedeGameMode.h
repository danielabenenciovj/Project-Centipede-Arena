#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HumanCentipedeGameMode.generated.h"

class AHumanCentipedeOrb;
class AHumanCentipedePowerUp;
enum class EPlayerColorType : uint8;

UCLASS(abstract)
class HUMANCENTIPEDE_API AHumanCentipedeGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHumanCentipedeGameMode();

	void PlayerDied(AController* VictimController, AController* KillerController);
	void SpawnOrbAtLocation(FVector Location, EPlayerColorType Color, float Value);

protected:
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	FTimerHandle MatchTimerHandle;
	void UpdateMatchTime();
	void EndMatch();
	void RespawnPlayer(AController* PlayerController);

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AHumanCentipedeOrb> OrbClass;

	int32 PlayerColorIndex;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnPoints;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AActor> SpawnPointClass;
};