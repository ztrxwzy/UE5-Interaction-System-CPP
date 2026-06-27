// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractItems/AInteractableButton.h"

// Sets default values
AAInteractableButton::AAInteractableButton()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root;
	Button = CreateDefaultSubobject<UStaticMeshComponent>("Button");
	Button->SetupAttachment(Root);
	Button->SetRelativeLocation(FVector::ZeroVector);
}

void AAInteractableButton::Interact_Implementation(AActor* Interactor)
{
	IInteractableInterface::Interact_Implementation(Interactor);
	if (!TargetDoor)
	{
		return;
	}
	TargetDoor->ToggleDoor();
}

FText AAInteractableButton::GetInteractionText_Implementation() const
{
	return FText::FromString("Press the Button");
}

