// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/HumanCentipedePowerUp_EMP.h"
#include "HumanCentipedeCharacter.h"
#include "Items/HumanCentipedeProjectile.h"

AHumanCentipedePowerUp_EMP::AHumanCentipedePowerUp_EMP()
{
	UIType = EPowerUpType::EMP;
}

void AHumanCentipedePowerUp_EMP::ExecutePowerUp(AHumanCentipedeCharacter* TargetCharacter)
{
	if (TargetCharacter && EMPProjectileClass)
	{
		TargetCharacter->EquipEMPWeapon(this);
	}
}