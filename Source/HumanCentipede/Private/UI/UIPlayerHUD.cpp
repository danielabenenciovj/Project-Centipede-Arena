#include "UI/UIPlayerHUD.h"
#include "UI/HumanCentipedeWidget.h"
#include "Blueprint/UserWidget.h"

void AUIPlayerHUD::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetOwningPlayerController();

	if (PC && PC->IsLocalPlayerController() && MainWidgetClass)
	{
		MainWidgetInstance = CreateWidget<UHumanCentipedeWidget>(PC, MainWidgetClass);
		if (MainWidgetInstance)
		{
			MainWidgetInstance->AddToViewport();
		}
	}
}