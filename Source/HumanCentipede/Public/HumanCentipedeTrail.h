#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HumanCentipedeTrail.generated.h"

class UBoxComponent;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedeTrail : public AActor
{
	GENERATED_BODY()

public:
	AHumanCentipedeTrail();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> CollisionBox;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};