// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractItems/AInteractablePickup.h"

#include "AInteractableDoor.h"

// Sets default values
AAInteractablePickup::AAInteractablePickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AAInteractablePickup::Interact_Implementation(AActor* Interactor)
{
	if (!TargetDoor)
	{
		return;
	}
	
	TargetDoor->UnlockDoor();
	Destroy();
}

FText AAInteractablePickup::GetInteractionText_Implementation() const
{
	return InteractionText;
}
