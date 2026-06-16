#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HumanCentipedePlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class AHumanCentipedePlayerState;
class UHumanCentipedeGameOverWidget;

UCLASS(abstract)
class HUMANCENTIPEDE_API AHumanCentipedePlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Input|Input Mappings")
	TArray<TObjectPtr<UInputMappingContext>> DefaultMappingContexts;

	UPROPERTY(EditAnywhere, Category = "Input|Input Mappings")
	TArray<TObjectPtr<UInputMappingContext>> MobileExcludedMappingContexts;

	UPROPERTY(EditAnywhere, Category = "Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	bool ShouldUseTouchControls() const;

public:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UHumanCentipedeGameOverWidget> GameOverWidgetClass;

	UFUNCTION(Client, Reliable)
	void ClientShowGameOver(AHumanCentipedePlayerState* WinnerState);
};