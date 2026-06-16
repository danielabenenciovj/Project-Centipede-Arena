#pragma once

#include "CoreMinimal.h"
#include "Items/HumanCentipedePowerUp.h"
#include "HumanCentipedePowerUp_Speed.generated.h"

class AHumanCentipedeCharacter;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedePowerUp_Speed : public AHumanCentipedePowerUp
{
	GENERATED_BODY()

public:
	AHumanCentipedePowerUp_Speed();
	virtual void ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter) override;

protected:
	FTimerHandle SpeedTimer;

	UPROPERTY()
	TObjectPtr<AHumanCentipedeCharacter> CachedTarget;

	void EndPowerUp();
};