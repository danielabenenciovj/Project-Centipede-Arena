#include "Items/HumanCentipedePowerUp_Magnet.h"
#include "HumanCentipedeCharacter.h"
#include "Components/HumanCentipedeInventoryComponent.h"
#include "Components/SphereComponent.h"
#include "TimerManager.h"

AHumanCentipedePowerUp_Magnet::AHumanCentipedePowerUp_Magnet()
{
	UIType = EPowerUpType::Magnet;
}

void AHumanCentipedePowerUp_Magnet::ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter)
{
	if (TargetCharacter && TargetCharacter->MagnetSphere)
	{
		CachedTarget = TargetCharacter;
		CachedTarget->MagnetSphere->SetSphereRadius(1500.f);

		if (CachedTarget->InventoryComp) CachedTarget->InventoryComp->ConsumeItem(this);

		GetWorldTimerManager().SetTimer(MagnetTimer, this, &AHumanCentipedePowerUp_Magnet::EndPowerUp, 5.0f, false);
	}
}

void AHumanCentipedePowerUp_Magnet::EndPowerUp()
{
	if (IsValid(CachedTarget) && CachedTarget->MagnetSphere)
	{
		CachedTarget->MagnetSphere->SetSphereRadius(0.f);
	}
	Destroy();
}