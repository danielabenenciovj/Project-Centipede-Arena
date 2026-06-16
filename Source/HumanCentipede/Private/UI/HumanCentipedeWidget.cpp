#include "UI/HumanCentipedeWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "HumanCentipedeGameState.h"
#include "HumanCentipedePlayerState.h"
#include "HumanCentipedeCharacter.h"
#include "Components/HumanCentipedeInventoryComponent.h"
#include "Items/HumanCentipedePowerUp.h"

void UHumanCentipedeWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!CachedGameState)
	{
		CachedGameState = GetWorld() ? GetWorld()->GetGameState<AHumanCentipedeGameState>() : nullptr;
	}

	if (CachedGameState)
	{
		int32 TotalSeconds = CachedGameState->MatchTimeRemaining;
		int32 Minutes = TotalSeconds / 60;
		int32 Seconds = TotalSeconds % 60;

		FString TimerString = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
		if (TimerText)
		{
			TimerText->SetText(FText::FromString(TimerString));
		}
	}

	APlayerController* PC = GetOwningPlayer();
	if (PC)
	{
		if (!CachedPlayerState)
		{
			CachedPlayerState = PC->GetPlayerState<AHumanCentipedePlayerState>();
		}

		AHumanCentipedeCharacter* CurrentPawn = Cast<AHumanCentipedeCharacter>(PC->GetPawn());
		if (CachedCharacter != CurrentPawn)
		{
			CachedCharacter = CurrentPawn;
		}
	}

	if (CachedPlayerState)
	{
		if (KillsText) KillsText->SetText(FText::AsNumber(CachedPlayerState->Kills));
		if (DeathsText) DeathsText->SetText(FText::AsNumber(CachedPlayerState->Deaths));
	}
	if (CachedCharacter && CachedCharacter->InventoryComp)
	{
		if (CachedCharacter->InventoryComp->Inventory.IsValidIndex(0) && CachedCharacter->InventoryComp->Inventory[0])
		{
			if (UTexture2D* Icon1 = CachedCharacter->InventoryComp->Inventory[0]->ItemIcon)
			{
				if (Img_Slot1)
				{
					Img_Slot1->SetBrushFromTexture(Icon1);
					Img_Slot1->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 1.f));
				}
			}
		}
		else
		{
			if (Img_Slot1) Img_Slot1->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.f));
		}

		if (CachedCharacter->InventoryComp->Inventory.IsValidIndex(1) && CachedCharacter->InventoryComp->Inventory[1])
		{
			if (UTexture2D* Icon2 = CachedCharacter->InventoryComp->Inventory[1]->ItemIcon)
			{
				if (Img_Slot2)
				{
					Img_Slot2->SetBrushFromTexture(Icon2);
					Img_Slot2->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 1.f));
				}
			}
		}
		else
		{
			if (Img_Slot2) Img_Slot2->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.f));
		}

		if (CrosshairImage)
		{
			CrosshairImage->SetVisibility(CachedCharacter->bIsAimingEMP ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		}
	}
	else
	{
		if (Img_Slot1) Img_Slot1->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.f));
		if (Img_Slot2) Img_Slot2->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.f));
		if (CrosshairImage) CrosshairImage->SetVisibility(ESlateVisibility::Hidden);
	}
}