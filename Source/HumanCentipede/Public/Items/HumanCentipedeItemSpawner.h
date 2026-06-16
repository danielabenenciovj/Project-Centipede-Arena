#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HumanCentipedeItemSpawner.generated.h"

class AHumanCentipedePowerUp;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedeItemSpawner : public AActor
{
	GENERATED_BODY()

public:
	AHumanCentipedeItemSpawner();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TArray<TSubclassOf<AHumanCentipedePowerUp>> PowerUpClasses;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float RespawnTime;

	FTimerHandle RespawnTimerHandle;

	void SpawnItem();

	UFUNCTION()
	void OnItemDestroyed(AActor* DestroyedActor);
};