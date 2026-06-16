#pragma once

#include "CoreMinimal.h"
#include "Items/HumanCentipedePowerUp.h"
#include "HumanCentipedePowerUp_Magnet.generated.h"

class AHumanCentipedeCharacter;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedePowerUp_Magnet : public AHumanCentipedePowerUp
{
	GENERATED_BODY()

public:
	AHumanCentipedePowerUp_Magnet();
	virtual void ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter) override;

protected:
	FTimerHandle MagnetTimer;

	UPROPERTY()
	TObjectPtr<AHumanCentipedeCharacter> CachedTarget;

	void EndPowerUp();
};