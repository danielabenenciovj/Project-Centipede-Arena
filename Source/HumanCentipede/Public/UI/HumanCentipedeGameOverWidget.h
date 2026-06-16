#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HumanCentipedeGameOverWidget.generated.h"

class AHumanCentipedePlayerState;
class UTextBlock;

UCLASS()
class HUMANCENTIPEDE_API UHumanCentipedeGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Game Over")
	TObjectPtr<AHumanCentipedePlayerState> WinnerState;

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_WinnerName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MyKills;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MyDeaths;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MyLength;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MyItemsBonus;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MyScore;
};