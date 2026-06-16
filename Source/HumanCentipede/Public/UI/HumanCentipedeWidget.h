#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HumanCentipedeWidget.generated.h"

class UTextBlock;
class UImage;
class AHumanCentipedeGameState;
class AHumanCentipedePlayerState;
class AHumanCentipedeCharacter;

UCLASS()
class HUMANCENTIPEDE_API UHumanCentipedeWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TimerText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> KillsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DeathsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Img_Slot1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Img_Slot2;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> CrosshairImage;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY()
	TObjectPtr<AHumanCentipedeGameState> CachedGameState;

	UPROPERTY()
	TObjectPtr<AHumanCentipedePlayerState> CachedPlayerState;

	UPROPERTY()
	TObjectPtr<AHumanCentipedeCharacter> CachedCharacter;
};