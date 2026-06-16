#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HumanCentipedePowerUp.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UTexture2D;
class AHumanCentipedeCharacter;

UENUM(BlueprintType)
enum class EPowerUpType : uint8
{
	None,
	SpeedBoost,
	Magnet,
	EMP
};

UCLASS(Abstract)
class HUMANCENTIPEDE_API AHumanCentipedePowerUp : public AActor
{
	GENERATED_BODY()

public:
	AHumanCentipedePowerUp();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PowerUp")
	EPowerUpType UIType;

	virtual void ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter);
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TObjectPtr<UTexture2D> ItemIcon;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(EditAnywhere, Category = "Effects")
	float RotationRate;
};