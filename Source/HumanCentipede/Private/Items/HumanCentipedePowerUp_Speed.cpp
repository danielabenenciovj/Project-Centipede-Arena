#include "Items/HumanCentipedePowerUp_Speed.h"
#include "HumanCentipedeCharacter.h"
#include "Components/HumanCentipedeInventoryComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

AHumanCentipedePowerUp_Speed::AHumanCentipedePowerUp_Speed()
{
	UIType = EPowerUpType::SpeedBoost;
}

void AHumanCentipedePowerUp_Speed::ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter)
{
	if (TargetCharacter)
	{
		CachedTarget = TargetCharacter;
		CachedTarget->GetCharacterMovement()->MaxWalkSpeed = 1000.f;

		if (CachedTarget->InventoryComp) CachedTarget->InventoryComp->ConsumeItem(this);

		GetWorldTimerManager().SetTimer(SpeedTimer, this, &AHumanCentipedePowerUp_Speed::EndPowerUp, 3.0f, false);
	}
}

void AHumanCentipedePowerUp_Speed::EndPowerUp()
{
	if (IsValid(CachedTarget) && CachedTarget->GetCharacterMovement())
	{
		CachedTarget->GetCharacterMovement()->MaxWalkSpeed = 500.f;
	}
	Destroy();
}