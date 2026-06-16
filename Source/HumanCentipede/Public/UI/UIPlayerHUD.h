#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UIPlayerHUD.generated.h"

class UHumanCentipedeWidget;

UCLASS()
class HUMANCENTIPEDE_API AUIPlayerHUD : public AHUD
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UHumanCentipedeWidget> MainWidgetClass;

	UPROPERTY()
	TObjectPtr<UHumanCentipedeWidget> MainWidgetInstance;

	virtual void BeginPlay() override;
};