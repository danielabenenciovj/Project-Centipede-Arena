#include "HumanCentipedeOrb.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Net/UnrealNetwork.h"
#include "HumanCentipedeCharacter.h"
#include "HumanCentipedePlayerState.h"

AHumanCentipedeOrb::AHumanCentipedeOrb()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->SetSphereRadius(30.f);
	CollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AHumanCentipedeOrb::OnOverlapBegin);

	TrailLengthValue = 50.0f;
	OrbColorType = EPlayerColorType::None;

	bIsMagnetized = false;
	MagnetTarget = nullptr;
}

void AHumanCentipedeOrb::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		OnRep_OrbColorType();
	}
}

void AHumanCentipedeOrb::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority() && bIsMagnetized)
	{
		if (IsValid(MagnetTarget))
		{
			FVector NewLocation = FMath::VInterpTo(GetActorLocation(), MagnetTarget->GetActorLocation(), DeltaTime, 12.0f);
			SetActorLocation(NewLocation);
		}
		else
		{
			bIsMagnetized = false;
			MagnetTarget = nullptr;
		}
	}
}

void AHumanCentipedeOrb::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (HasAuthority() && OtherActor)
	{
		if (AHumanCentipedeCharacter* HitCharacter = Cast<AHumanCentipedeCharacter>(OtherActor))
		{
			if (OtherComp == HitCharacter->MagnetSphere)
			{
				bIsMagnetized = true;
				MagnetTarget = HitCharacter;
			}
			else if (OtherComp == HitCharacter->GetCapsuleComponent())
			{
				if (AHumanCentipedePlayerState* PS = HitCharacter->GetPlayerState<AHumanCentipedePlayerState>())
				{
					PS->TrailLength += TrailLengthValue;
					Destroy();
				}
			}
		}
	}
}

void AHumanCentipedeOrb::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AHumanCentipedeOrb, OrbColorType);
	DOREPLIFETIME(AHumanCentipedeOrb, TrailLengthValue);
}

void AHumanCentipedeOrb::OnRep_OrbColorType()
{
	if (MeshComp && OrbColorType != EPlayerColorType::None)
	{
		UMaterialInstanceDynamic* DynMat = MeshComp->CreateAndSetMaterialInstanceDynamic(0);
		if (DynMat)
		{
			FLinearColor ActualColor;
			switch (OrbColorType)
			{
			case EPlayerColorType::Red: ActualColor = FLinearColor(1.0f, 0.0f, 0.0f, 1.0f); break;
			case EPlayerColorType::Blue: ActualColor = FLinearColor(0.0f, 0.0f, 1.0f, 1.0f); break;
			case EPlayerColorType::Green: ActualColor = FLinearColor(0.0f, 1.0f, 0.0f, 1.0f); break;
			case EPlayerColorType::Yellow: ActualColor = FLinearColor(1.0f, 1.0f, 0.0f, 1.0f); break;
			default: ActualColor = FLinearColor::White; break;
			}

			DynMat->SetVectorParameterValue(FName("ColorEsfera"), ActualColor);
		}
	}
}