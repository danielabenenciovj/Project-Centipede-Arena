#include "HumanCentipedeTrail.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "HumanCentipedeCharacter.h"
#include "HumanCentipedeGameMode.h"

AHumanCentipedeTrail::AHumanCentipedeTrail()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionBox->SetBoxExtent(FVector(15.f, 20.f, 10.f));

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AHumanCentipedeTrail::OnOverlapBegin);
}

void AHumanCentipedeTrail::BeginPlay()
{
	Super::BeginPlay();
}

void AHumanCentipedeTrail::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (HasAuthority() && OtherActor && OtherActor != this)
	{
		AHumanCentipedeCharacter* HitCharacter = Cast<AHumanCentipedeCharacter>(OtherActor);
		if (HitCharacter && OtherActor != GetOwner())
		{
			if (OtherComp == HitCharacter->GetCapsuleComponent())
			{
				AHumanCentipedeGameMode* GameMode = Cast<AHumanCentipedeGameMode>(GetWorld()->GetAuthGameMode());
				if (GameMode)
				{
					AController* VictimController = HitCharacter->GetController();
					AController* KillerController = nullptr;
					if (AActor* TrailOwner = GetOwner())
					{
						if (APawn* OwnerPawn = Cast<APawn>(TrailOwner))
						{
							KillerController = OwnerPawn->GetController();
						}
					}
					GameMode->PlayerDied(VictimController, KillerController);
				}
			}
		}
	}
}