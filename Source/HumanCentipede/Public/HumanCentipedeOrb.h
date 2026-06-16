#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HumanCentipedePlayerState.h"
#include "HumanCentipedeOrb.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class AHumanCentipedeCharacter;

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedeOrb : public AActor
{
	GENERATED_BODY()

public:
	AHumanCentipedeOrb();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComp;

	UPROPERTY(ReplicatedUsing = OnRep_OrbColorType, BlueprintReadOnly, Category = "Stats")
	EPlayerColorType OrbColorType;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	float TrailLengthValue;

	UFUNCTION()
	void OnRep_OrbColorType();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool bIsMagnetized;

	UPROPERTY()
	TObjectPtr<AHumanCentipedeCharacter> MagnetTarget;
};