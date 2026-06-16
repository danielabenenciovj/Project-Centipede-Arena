#include "HumanCentipedeCharacter.h"
#include "HumanCentipedeTrail.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "Camera/CameraComponent.h"
#include "HumanCentipedePlayerState.h"
#include "Components/CapsuleComponent.h"
#include "NiagaraComponent.h"
#include "HumanCentipedeGameMode.h"
#include "Animation/AnimInstance.h"
#include "Items/HumanCentipedeProjectile.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "HumanCentipede.h"
#include "Components/HumanCentipedeInventoryComponent.h"
#include "Components/SphereComponent.h"
#include "Items/HumanCentipedePowerUp_EMP.h"
#include "Items/HumanCentipedePowerUp.h"
#include "Engine/Engine.h"

AHumanCentipedeCharacter::AHumanCentipedeCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->bCanWalkOffLedges = true;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->SetCrouchedHalfHeight(15.0f);
	GetCharacterMovement()->MaxWalkSpeedCrouched = 500.f;

	TrailNiagaraComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailNiagaraComp"));
	TrailNiagaraComp->SetupAttachment(RootComponent);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	MagnetSphere = CreateDefaultSubobject<USphereComponent>(TEXT("MagnetSphere"));
	MagnetSphere->SetupAttachment(RootComponent);
	MagnetSphere->SetSphereRadius(0.f);
	MagnetSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	InventoryComp = CreateDefaultSubobject<UHumanCentipedeInventoryComponent>(TEXT("InventoryComp"));

	SegmentSpacing = 50.0f;
	TrailZOffset = 0.f;
	LastAppliedColorType = EPlayerColorType::None;
	LastAppliedLength = -1.0f;

	EMPWeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EMPWeaponMesh"));
	EMPWeaponMesh->SetupAttachment(GetMesh(), TEXT("hand_r"));
	EMPWeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EMPWeaponMesh->SetVisibility(false);
	bIsAimingEMP = false;
	EquippedEMPItem = nullptr;
	AimTargetArmLength = 150.0f;
	AimSocketOffset = FVector(0.f, 50.f, 20.f);

}

void AHumanCentipedeCharacter::BeginPlay()
{
	Super::BeginPlay();

	LastSegmentLocation = GetActorLocation();

	DefaultCapsuleHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	DefaultMeshRelativeLocation = GetMesh()->GetRelativeLocation();
	ZeroSpeedDuration = 0.0f;

	if (EMPWeaponMesh)
	{
		EMPWeaponMesh->SetVisibility(false);
	}

	GetWorldTimerManager().SetTimer(TrailLogicTimerHandle, this, &AHumanCentipedeCharacter::UpdateTrailLogic, 0.033f, true);
}

void AHumanCentipedeCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AHumanCentipedeCharacter, bIsAimingEMP);
	DOREPLIFETIME(AHumanCentipedeCharacter, EquippedEMPItem); 
}

void AHumanCentipedeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddMovementInput(GetActorForwardVector(), 1.0f);

	float TargetArm = bIsAimingEMP ? AimTargetArmLength : 400.0f;
	FVector TargetOffset = bIsAimingEMP ? AimSocketOffset : FVector::ZeroVector;

	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetArm, DeltaTime, 15.0f);
		CameraBoom->SocketOffset = FMath::VInterpTo(CameraBoom->SocketOffset, TargetOffset, DeltaTime, 15.0f);
	}

	if (TrailNiagaraComp)
	{
		AHumanCentipedePlayerState* PS = GetPlayerState<AHumanCentipedePlayerState>();
		if (PS)
		{
			float VisualMaxSegments = FMath::FloorToInt(PS->TrailLength / SegmentSpacing);
			float ExactPhysicalLength = (VisualMaxSegments * SegmentSpacing) + 30.0f;

			float CurrentMaxSpeed = GetCharacterMovement()->MaxWalkSpeed;

			if (CurrentMaxSpeed < 10.0f) CurrentMaxSpeed = 500.0f;

			TrailNiagaraComp->SetVariableFloat(FName("User.RibbonLifetime"), (ExactPhysicalLength / CurrentMaxSpeed) + 0.1f);
		}

		if (GetVelocity().Size2D() < 45.0f) ZeroSpeedDuration += DeltaTime;
		else ZeroSpeedDuration = 0.0f;

		TrailNiagaraComp->SetCustomTimeDilation(ZeroSpeedDuration >= 0.1f ? 0.001f : 1.0f);
	}
}

void AHumanCentipedeCharacter::UpdateTrailLogic()
{
	AHumanCentipedePlayerState* PS = GetPlayerState<AHumanCentipedePlayerState>();
	if (!PS) return;

	if (HasAuthority())
	{
		FVector CurrentLocation = GetActorLocation();
		while (FVector::Distance(CurrentLocation, LastSegmentLocation) >= SegmentSpacing)
		{
			FVector Direction = (CurrentLocation - LastSegmentLocation).GetSafeNormal();
			LastSegmentLocation = LastSegmentLocation + (Direction * SegmentSpacing);

			FVector SpawnLocation = LastSegmentLocation + FVector(0.f, 0.f, TrailZOffset);

			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			if (TrailClass)
			{
				AHumanCentipedeTrail* NewTrail = GetWorld()->SpawnActor<AHumanCentipedeTrail>(TrailClass, SpawnLocation, Direction.Rotation(), SpawnParams);
				if (NewTrail) ActiveSegments.Add(NewTrail);
			}
		}

		int32 MaxSegments = FMath::FloorToInt(PS->TrailLength / SegmentSpacing);
		while (ActiveSegments.Num() > MaxSegments && ActiveSegments.Num() > 0)
		{
			if (ActiveSegments[0]) ActiveSegments[0]->Destroy();
			ActiveSegments.RemoveAt(0);
		}

		TrailNiagaraComp->SetVariableInt(FName("User.NumSegments"), ActiveSegments.Num());
	}

	if (PS->SelectedColorType != LastAppliedColorType)
	{
		TrailNiagaraComp->SetVariableLinearColor(FName("User.PlayerColor"), PS->GetPlayerLinearColor());
		TrailNiagaraComp->ReinitializeSystem();
		LastAppliedColorType = PS->SelectedColorType;
	}
}

void AHumanCentipedeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		EnhancedInputComponent->BindAction(RollAction, ETriggerEvent::Started, this, &AHumanCentipedeCharacter::DoRoll);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHumanCentipedeCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AHumanCentipedeCharacter::Look);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AHumanCentipedeCharacter::Look);
		EnhancedInputComponent->BindAction(UseItem1Action, ETriggerEvent::Started, this, &AHumanCentipedeCharacter::UseItem1);
		EnhancedInputComponent->BindAction(UseItem2Action, ETriggerEvent::Started, this, &AHumanCentipedeCharacter::UseItem2);

		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AHumanCentipedeCharacter::ShootEMP);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AHumanCentipedeCharacter::StartAiming);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AHumanCentipedeCharacter::StopAiming);
	}
}

void AHumanCentipedeCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	DoMove(MovementVector.X, MovementVector.Y);
}

void AHumanCentipedeCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AHumanCentipedeCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AHumanCentipedeCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AHumanCentipedeCharacter::DoJumpStart()
{
	Jump();
}

void AHumanCentipedeCharacter::DoJumpEnd()
{
	StopJumping();
}

void AHumanCentipedeCharacter::DoRoll()
{
	bool bIsRolling = false;

	if (GetMesh() && GetMesh()->GetAnimInstance())
	{
		bIsRolling = GetMesh()->GetAnimInstance()->Montage_IsPlaying(RollMontage);
	}

	if (GetCharacterMovement()->IsMovingOnGround() && !bIsRolling && RollMontage)
	{
		ServerDoRoll();
	}
}

void AHumanCentipedeCharacter::ServerDoRoll_Implementation()
{
	MulticastDoRoll();
}

void AHumanCentipedeCharacter::MulticastDoRoll_Implementation()
{
	if (RollMontage)
	{
		float MontageDuration = PlayAnimMontage(RollMontage);
		Crouch();
		FTimerHandle RollTimer;
		GetWorldTimerManager().SetTimer(RollTimer, this, &AHumanCentipedeCharacter::EndRoll, MontageDuration - 0.1f, false);
	}
}

void AHumanCentipedeCharacter::EndRoll()
{
	UnCrouch();
}

void AHumanCentipedeCharacter::UseItem1()
{
	ServerUseItem(0);
}

void AHumanCentipedeCharacter::UseItem2()
{
	ServerUseItem(1);
}

void AHumanCentipedeCharacter::ServerUseItem_Implementation(int32 SlotIndex)
{
	if (InventoryComp)
	{
		InventoryComp->ExecuteItem(SlotIndex);

		if (AHumanCentipedePlayerState* PS = GetPlayerState<AHumanCentipedePlayerState>())
		{
			PS->ItemsUsed++;
		}
	}
}

void AHumanCentipedeCharacter::EquipEMPWeapon(AHumanCentipedePowerUp_EMP* EMPItem)
{
	if (HasAuthority())
	{
		EquippedEMPItem = EMPItem;
		MulticastToggleEMPWeapon(true);
	}
}

void AHumanCentipedeCharacter::MulticastToggleEMPWeapon_Implementation(bool bShow)
{
	if (EMPWeaponMesh)
	{
		EMPWeaponMesh->SetVisibility(bShow);
	}
}

void AHumanCentipedeCharacter::StartAiming()
{
	if (EquippedEMPItem)
	{
		bIsAimingEMP = true;
		ServerSetAiming(true);

		bUseControllerRotationYaw = true;
		GetCharacterMovement()->bOrientRotationToMovement = false;
	}
}

void AHumanCentipedeCharacter::StopAiming()
{
	if (EquippedEMPItem)
	{
		bIsAimingEMP = false;
		ServerSetAiming(false);

		bUseControllerRotationYaw = false;
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
}

void AHumanCentipedeCharacter::ServerSetAiming_Implementation(bool bIsAiming)
{
	bIsAimingEMP = bIsAiming;
}

void AHumanCentipedeCharacter::ShootEMP()
{
	if (bIsAimingEMP && EquippedEMPItem)
	{
		ServerShootEMP();

		bIsAimingEMP = false;
		bUseControllerRotationYaw = false;
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
}

void AHumanCentipedeCharacter::ServerShootEMP_Implementation()
{
	if (bIsAimingEMP && EquippedEMPItem && EquippedEMPItem->EMPProjectileClass)
	{
		FVector CameraLoc = FollowCamera->GetComponentLocation();
		FVector TraceEnd = CameraLoc + (FollowCamera->GetForwardVector() * 10000.f);

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		FVector TargetLocation = TraceEnd;
		if (GetWorld()->LineTraceSingleByChannel(HitResult, CameraLoc, TraceEnd, ECC_Visibility, QueryParams))
		{
			TargetLocation = HitResult.ImpactPoint;
		}

		FVector MuzzleLocation = EMPWeaponMesh->GetSocketLocation(FName("Muzzle"));
		FRotator SpawnRotation = (TargetLocation - MuzzleLocation).Rotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		GetWorld()->SpawnActor<AHumanCentipedeProjectile>(EquippedEMPItem->EMPProjectileClass, MuzzleLocation, SpawnRotation, SpawnParams);

		bIsAimingEMP = false;
		MulticastToggleEMPWeapon(false);

		if (InventoryComp) InventoryComp->ConsumeItem(EquippedEMPItem);

		EquippedEMPItem->Destroy();
		EquippedEMPItem = nullptr;

		if (AHumanCentipedePlayerState* PS = GetPlayerState<AHumanCentipedePlayerState>())
		{
			PS->ItemsUsed++;
		}
	}

}

void AHumanCentipedeCharacter::MulticastPlayShootAnim_Implementation()
{
	if (ShootMontage)
	{
		PlayAnimMontage(ShootMontage);
	}
}

void AHumanCentipedeCharacter::Destroyed()
{
	if (HasAuthority() && InventoryComp)
	{
		for (AHumanCentipedePowerUp* Item : InventoryComp->Inventory)
		{
			if (Item)
			{
				Item->Destroy();
			}
		}
		InventoryComp->Inventory.Empty();
	}

	Super::Destroyed();
}

void AHumanCentipedeCharacter::SeverTrail(AHumanCentipedeTrail* HitSegment)
{
	if (!HasAuthority() || !HitSegment) return;

	int32 SegmentIndex = ActiveSegments.Find(HitSegment);
	if (SegmentIndex != INDEX_NONE)
	{
		int32 SegmentsToCut = SegmentIndex + 1;
		AHumanCentipedePlayerState* PS = GetPlayerState<AHumanCentipedePlayerState>();
		AHumanCentipedeGameMode* GM = Cast<AHumanCentipedeGameMode>(GetWorld()->GetAuthGameMode());

		if (PS && GM)
		{
			PS->TrailLength = FMath::Max(0.0f, PS->TrailLength - (SegmentsToCut * SegmentSpacing));

			for (int32 i = 0; i <= SegmentIndex; ++i)
			{
				if (ActiveSegments[i])
				{
					FVector SpawnLoc = ActiveSegments[i]->GetActorLocation();
					GM->SpawnOrbAtLocation(SpawnLoc, PS->SelectedColorType, SegmentSpacing);
					ActiveSegments[i]->Destroy();
				}
			}

			ActiveSegments.RemoveAt(0, SegmentsToCut);
		}
	}
}