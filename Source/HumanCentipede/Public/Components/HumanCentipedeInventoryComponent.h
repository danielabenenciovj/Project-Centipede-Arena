#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HumanCentipedeInventoryComponent.generated.h"

class AHumanCentipedePowerUp;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HUMANCENTIPEDE_API UHumanCentipedeInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHumanCentipedeInventoryComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Inventory")
	TArray<TObjectPtr<AHumanCentipedePowerUp>> Inventory;

	bool AddPowerUp(AHumanCentipedePowerUp* NewItem);
	void ExecuteItem(int32 SlotIndex);
	void ConsumeItem(AHumanCentipedePowerUp* ItemToConsume);
};