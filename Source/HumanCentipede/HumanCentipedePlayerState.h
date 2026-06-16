#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "HumanCentipedePlayerState.generated.h"

UENUM(BlueprintType)
enum class EPlayerColorType : uint8
{
	None,
	Red,
	Blue,
	Green,
	Yellow
};

UCLASS()
class HUMANCENTIPEDE_API AHumanCentipedePlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AHumanCentipedePlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Score")
	int32 Kills;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Score")
	int32 Deaths;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 ItemsUsed;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Score")
	float TrailLength;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Appearance")
	EPlayerColorType SelectedColorType;

	FLinearColor GetPlayerLinearColor() const;

	virtual void BeginPlay() override;
};