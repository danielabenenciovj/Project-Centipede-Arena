#include "HumanCentipedePlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "UI/HumanCentipedeGameOverWidget.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "HumanCentipede.h"
#include "Widgets/Input/SVirtualJoystick.h"
#include "HumanCentipedePlayerState.h"

void AHumanCentipedePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			MobileControlsWidget->AddToPlayerScreen(0);
		}
		else
		{
			UE_LOG(LogHumanCentipede, Error, TEXT("Could not spawn mobile controls widget."));
		}
	}
}

void AHumanCentipedePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

bool AHumanCentipedePlayerController::ShouldUseTouchControls() const
{
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AHumanCentipedePlayerController::ClientShowGameOver_Implementation(AHumanCentipedePlayerState* WinnerState)
{
	if (GameOverWidgetClass && IsLocalPlayerController())
	{
		UHumanCentipedeGameOverWidget* GameOverWidget = CreateWidget<UHumanCentipedeGameOverWidget>(this, GameOverWidgetClass);
		if (GameOverWidget)
		{
			GameOverWidget->WinnerState = WinnerState;

			GameOverWidget->AddToViewport();
			SetInputMode(FInputModeUIOnly());
			bShowMouseCursor = true;
		}
	}
}
