// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/HumanCentipedeProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "HumanCentipedeTrail.h"
#include "HumanCentipedeCharacter.h"

AHumanCentipedeProjectile::AHumanCentipedeProjectile()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	CollisionComp->InitSphereRadius(15.0f);
	CollisionComp->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = CollisionComp;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 2500.f;
	ProjectileMovement->MaxSpeed = 2500.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;

	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AHumanCentipedeProjectile::OnOverlapBegin);
}

void AHumanCentipedeProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void AHumanCentipedeProjectile::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (HasAuthority() && OtherActor && OtherActor != GetOwner())
	{
		if (AHumanCentipedeTrail* Trail = Cast<AHumanCentipedeTrail>(OtherActor))
		{
			if (Trail->GetOwner() != GetOwner())
			{
				if (AHumanCentipedeCharacter* HitCharacter = Cast<AHumanCentipedeCharacter>(Trail->GetOwner()))
				{
					HitCharacter->SeverTrail(Trail);
				}
				Destroy();
			}
		}
	}
}