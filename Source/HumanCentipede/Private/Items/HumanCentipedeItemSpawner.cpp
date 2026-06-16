// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/HumanCentipedeItemSpawner.h"
#include "Items/HumanCentipedePowerUp.h"

AHumanCentipedeItemSpawner::AHumanCentipedeItemSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
	RespawnTime = 15.0f;
}

void AHumanCentipedeItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		SpawnItem();
	}
}

void AHumanCentipedeItemSpawner::SpawnItem()
{
	if (PowerUpClasses.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, PowerUpClasses.Num() - 1);
		TSubclassOf<AHumanCentipedePowerUp> SelectedClass = PowerUpClasses[RandomIndex];

		if (SelectedClass)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			AHumanCentipedePowerUp* SpawnedItem = GetWorld()->SpawnActor<AHumanCentipedePowerUp>(SelectedClass, GetActorTransform(), SpawnParams);
			if (SpawnedItem)
			{
				SpawnedItem->OnDestroyed.AddDynamic(this, &AHumanCentipedeItemSpawner::OnItemDestroyed);
			}
		}
	}
}

void AHumanCentipedeItemSpawner::OnItemDestroyed(AActor* DestroyedActor)
{
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AHumanCentipedeItemSpawner::SpawnItem, RespawnTime, false);
}