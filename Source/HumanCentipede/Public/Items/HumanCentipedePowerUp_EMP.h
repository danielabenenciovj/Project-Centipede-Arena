#pragma once

#include "CoreMinimal.h"
#include "Items/HumanCentipedePowerUp.h"
#include "HumanCentipedePowerUp_EMP.generated.h"

class AHumanCentipedeCharacter;
class AHumanCentipedeProjectile;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedePowerUp_EMP : public AHumanCentipedePowerUp
{
	GENERATED_BODY()

public:
	AHumanCentipedePowerUp_EMP();
	virtual void ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter) override;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AHumanCentipedeProjectile> EMPProjectileClass;
};