// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/HumanCentipedePowerUp.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "HumanCentipedeCharacter.h"
#include "Components/HumanCentipedeInventoryComponent.h"

AHumanCentipedePowerUp::AHumanCentipedePowerUp()
{
	PrimaryActorTick.bCanEverTick = true;

	RotationRate = 90.0f;
	bReplicates = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->SetSphereRadius(60.f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	UIType = EPowerUpType::None;
}

void AHumanCentipedePowerUp::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AHumanCentipedePowerUp::OnOverlapBegin);
	}
}

void AHumanCentipedePowerUp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddActorLocalRotation(FRotator(0.f, RotationRate * DeltaTime, 0.f));
}

void AHumanCentipedePowerUp::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (HasAuthority() && OtherActor)
	{
		AHumanCentipedeCharacter* HitCharacter = Cast<AHumanCentipedeCharacter>(OtherActor);
		if (HitCharacter && HitCharacter->InventoryComp && HitCharacter->InventoryComp->AddPowerUp(this))
		{
			SetActorHiddenInGame(true);
			CollisionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			AttachToActor(HitCharacter, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
			SetOwner(HitCharacter);
		}
	}
}

void AHumanCentipedePowerUp::ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter)
{
	Destroy();
}