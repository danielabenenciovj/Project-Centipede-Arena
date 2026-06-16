#include "UI/HumanCentipedeGameOverWidget.h"
#include "Components/TextBlock.h"
#include "HumanCentipedePlayerState.h"
#include "GameFramework/PlayerController.h"

void UHumanCentipedeGameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (WinnerState)
	{
		if (Txt_WinnerName)
		{
			Txt_WinnerName->SetText(FText::FromString(WinnerState->GetPlayerName()));
		}
	}

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (AHumanCentipedePlayerState* MyPS = PC->GetPlayerState<AHumanCentipedePlayerState>())
		{
			if (Txt_MyKills) Txt_MyKills->SetText(FText::AsNumber(MyPS->Kills));
			if (Txt_MyDeaths) Txt_MyDeaths->SetText(FText::AsNumber(MyPS->Deaths));

			int32 FinalMeters = FMath::FloorToInt(MyPS->TrailLength / 100.0f);
			int32 TrailPoints = FinalMeters * 100;

			int32 ItemsUsedCount = MyPS->ItemsUsed;
			int32 ItemsBonusPoints = ItemsUsedCount * 30;

			int32 TotalScore = (MyPS->Kills * 100) + TrailPoints - (MyPS->Deaths * 50) + ItemsBonusPoints;

			if (Txt_MyLength)
			{
				FString LengthCalcText = FString::Printf(TEXT("%d x 100 = %d"), FinalMeters, TrailPoints);
				Txt_MyLength->SetText(FText::FromString(LengthCalcText));
			}

			if (Txt_MyItemsBonus)
			{
				FString ItemsCalcText = FString::Printf(TEXT("%d x 30 = %d"), ItemsUsedCount, ItemsBonusPoints);
				Txt_MyItemsBonus->SetText(FText::FromString(ItemsCalcText));
			}

			if (Txt_MyScore) Txt_MyScore->SetText(FText::AsNumber(TotalScore));
		}
	}
}