#include "HumanCentipedeGameMode.h"
#include "HumanCentipedeGameState.h"
#include "HumanCentipedePlayerState.h"
#include "HumanCentipedeTrail.h" 
#include "HumanCentipedeOrb.h"
#include "Items/HumanCentipedePowerUp.h"
#include "EngineUtils.h"         
#include "GameFramework/Controller.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/TargetPoint.h"
#include "HumanCentipedePlayerController.h"
#include "CollisionQueryParams.h" 

AHumanCentipedeGameMode::AHumanCentipedeGameMode()
{
	GameStateClass = AHumanCentipedeGameState::StaticClass();
	PlayerStateClass = AHumanCentipedePlayerState::StaticClass();
	PlayerColorIndex = 1;

}

void AHumanCentipedeGameMode::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(MatchTimerHandle, this, &AHumanCentipedeGameMode::UpdateMatchTime, 1.0f, true);

	TArray<AActor*> FoundTargetPoints;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATargetPoint::StaticClass(), FoundTargetPoints);

	if (SpawnPointClass)
	{
		for (int32 i = FoundTargetPoints.Num() - 1; i > 0; i--)
		{
			int32 j = FMath::RandRange(0, i);
			FoundTargetPoints.Swap(i, j);
		}

		int32 MaxSpawners = 5;
		int32 SpawnsCreated = 0;

		for (AActor* TP : FoundTargetPoints)
		{
			if (TP)
			{
				if (SpawnsCreated < MaxSpawners)
				{
					FActorSpawnParameters SpawnParams;
					SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

					GetWorld()->SpawnActor<AActor>(SpawnPointClass, TP->GetActorTransform(), SpawnParams);
					SpawnsCreated++;
				}

				TP->Destroy();
			}
		}
	}
	else
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("ERROR: Te olvidaste de asignar la SpawnPointClass en tu BP_GameMode"));
	}
}

void AHumanCentipedeGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AHumanCentipedePlayerState* PS = NewPlayer->GetPlayerState<AHumanCentipedePlayerState>())
	{
		PS->SelectedColorType = static_cast<EPlayerColorType>(PlayerColorIndex);

		PlayerColorIndex++;
		if (PlayerColorIndex > 4)
		{
			PlayerColorIndex = 1;
		}
	}
}

void AHumanCentipedeGameMode::UpdateMatchTime()
{
	if (AHumanCentipedeGameState* GS = GetGameState<AHumanCentipedeGameState>())
	{
		if (GS->CurrentMatchState != EMatchState::Playing) return;

		int32 CurrentHighest = 0;
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (APlayerController* PC = It->Get())
			{
				if (AHumanCentipedePlayerState* PS = PC->GetPlayerState<AHumanCentipedePlayerState>())
				{
					int32 MetrosFinales = FMath::FloorToInt(PS->TrailLength / 100.0f);
					int32 PuntosPorEstela = MetrosFinales * 100;

					int32 Score = (PS->Kills * 100) + PuntosPorEstela - (PS->Deaths * 50) + (PS->ItemsUsed * 30);

					if (Score > CurrentHighest)
					{
						CurrentHighest = Score;
					}
				}
			}
		}
		GS->GlobalHighestScore = CurrentHighest;

		if (GS->MatchTimeRemaining > 0)
		{
			GS->MatchTimeRemaining--;
		}
		else
		{
			GetWorldTimerManager().ClearTimer(MatchTimerHandle);
			EndMatch();
		}
	}
}
void AHumanCentipedeGameMode::EndMatch()
{
	if (AHumanCentipedeGameState* GS = GetGameState<AHumanCentipedeGameState>())
	{
		GS->CurrentMatchState = EMatchState::Finished;
	}

	AHumanCentipedePlayerState* Winner = nullptr;
	int32 HighestScore = -999999;

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (APlayerController* PC = It->Get())
		{
			if (AHumanCentipedePlayerState* PS = PC->GetPlayerState<AHumanCentipedePlayerState>())
			{
				int32 MetrosFinales = FMath::FloorToInt(PS->TrailLength / 100.0f);
				int32 PuntosPorEstela = MetrosFinales * 100;

				int32 Score = (PS->Kills * 100) + PuntosPorEstela - (PS->Deaths * 50) + (PS->ItemsUsed * 30);

				if (Score > HighestScore)
				{
					HighestScore = Score;
					Winner = PS;
				}
			}
		}
	}

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (AHumanCentipedePlayerController* PC = Cast<AHumanCentipedePlayerController>(It->Get()))
		{
			PC->ClientShowGameOver(Winner);
		}
	}
}

void AHumanCentipedeGameMode::RespawnPlayer(AController* PlayerController)
{
	if (PlayerController)
	{
		RestartPlayer(PlayerController);
	}
}

void AHumanCentipedeGameMode::PlayerDied(AController* VictimController, AController* KillerController)
{
	if (!VictimController) return;

	APawn* VictimPawn = VictimController->GetPawn();
	if (!VictimPawn || VictimPawn->IsActorBeingDestroyed()) return;

	AHumanCentipedePlayerState* VictimPS = VictimController->GetPlayerState<AHumanCentipedePlayerState>();
	if (VictimPS)
	{
		VictimPS->Deaths++;

		if (OrbClass)
		{
			float LengthPerOrb = 50.0f;
			int32 OrbsToSpawn = FMath::Max(1, FMath::FloorToInt(VictimPS->TrailLength / LengthPerOrb));

			VictimPS->TrailLength = 300.0f;
			FVector BaseSpawnLoc = VictimPawn->GetActorLocation();

			for (int32 i = 0; i < OrbsToSpawn; ++i)
			{
				FVector SpawnLoc = BaseSpawnLoc + FVector(FMath::RandRange(-150.f, 150.f), FMath::RandRange(-150.f, 150.f), 50.f);
				FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLoc);

				AHumanCentipedeOrb* SpawnedOrb = GetWorld()->SpawnActorDeferred<AHumanCentipedeOrb>(
					OrbClass,
					SpawnTransform,
					nullptr,
					nullptr,
					ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn
				);

				if (SpawnedOrb)
				{
					SpawnedOrb->OrbColorType = VictimPS->SelectedColorType;
					SpawnedOrb->TrailLengthValue = LengthPerOrb;

					SpawnedOrb->FinishSpawning(SpawnTransform);
				}
			}
		}
	}

	if (KillerController && KillerController != VictimController)
	{
		if (AHumanCentipedePlayerState* KillerPS = KillerController->GetPlayerState<AHumanCentipedePlayerState>())
		{
			KillerPS->Kills++;
		}
	}

	for (TActorIterator<AHumanCentipedeTrail> It(GetWorld()); It; ++It)
	{
		if (It->GetOwner() == VictimPawn)
		{
			It->Destroy();
		}
	}

	VictimController->UnPossess();
	VictimPawn->Destroy();

	FTimerHandle RespawnTimer;
	FTimerDelegate RespawnDelegate = FTimerDelegate::CreateUObject(this, &AHumanCentipedeGameMode::RespawnPlayer, VictimController);
	GetWorldTimerManager().SetTimer(RespawnTimer, RespawnDelegate, 3.0f, false);
}


void AHumanCentipedeGameMode::SpawnOrbAtLocation(FVector Location, EPlayerColorType Color, float Value)
{
	if (OrbClass)
	{
		FTransform SpawnTransform(FRotator::ZeroRotator, Location);
		AHumanCentipedeOrb* SpawnedOrb = GetWorld()->SpawnActorDeferred<AHumanCentipedeOrb>(
			OrbClass,
			SpawnTransform,
			nullptr,
			nullptr,
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn
		);

		if (SpawnedOrb)
		{
			SpawnedOrb->OrbColorType = Color;
			SpawnedOrb->TrailLengthValue = Value;
			SpawnedOrb->FinishSpawning(SpawnTransform);
		}
	}
}