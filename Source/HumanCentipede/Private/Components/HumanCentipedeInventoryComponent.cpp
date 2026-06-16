// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HumanCentipedeInventoryComponent.h"
#include "Net/UnrealNetwork.h"
#include "HumanCentipedeCharacter.h"
#include "Items/HumanCentipedePowerUp.h"

UHumanCentipedeInventoryComponent::UHumanCentipedeInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UHumanCentipedeInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UHumanCentipedeInventoryComponent, Inventory);
}

bool UHumanCentipedeInventoryComponent::AddPowerUp(AHumanCentipedePowerUp* NewItem)
{
	if (Inventory.Num() < 2 && NewItem != nullptr)
	{
		Inventory.Add(NewItem);
		return true;
	}
	return false;
}

void UHumanCentipedeInventoryComponent::ExecuteItem(int32 SlotIndex)
{
	if (GetOwner()->HasAuthority() && Inventory.IsValidIndex(SlotIndex) && Inventory[SlotIndex] != nullptr)
	{
		AHumanCentipedePowerUp* ItemToUse = Inventory[SlotIndex];

		AHumanCentipedeCharacter* OwnerChar = Cast<AHumanCentipedeCharacter>(GetOwner());
		if (OwnerChar)
		{
			ItemToUse->ExecutePowerUp(OwnerChar);
		}
	}
}

void UHumanCentipedeInventoryComponent::ConsumeItem(AHumanCentipedePowerUp* ItemToConsume)
{
	if (GetOwner()->HasAuthority() && ItemToConsume)
	{
		Inventory.RemoveSingle(ItemToConsume);
	}
}