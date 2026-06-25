// Fill out your copyright notice in the Description page of Project Settings.


#include "Engine/Light.h"
#include "InteractionSystem/InteractItems/InteractableLightSwitch.h"

// Sets default values
AInteractableLightSwitch::AInteractableLightSwitch()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(FName("Root"));
	RootComponent = Root;
	LightSwitch = CreateDefaultSubobject<UStaticMeshComponent>(FName("LightSwitch"));
	LightSwitch->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AInteractableLightSwitch::BeginPlay()
{
	Super::BeginPlay();
	
}

void AInteractableLightSwitch::Interact_Implementation(AActor* Interactor)
{
	IInteractableInterface::Interact_Implementation(Interactor);
	if (LightsLinked.IsEmpty())
	{
		UE_LOG(LogTemp,Warning,TEXT("No Lights are currently active"));
		return;
	}
	if (!bLightOn)
	{
		for (ALight* Light : LightsLinked)
		{
			if (!Light)
			{
				continue;
			}
			Light->SetActorHiddenInGame(true);
		}
		bLightOn = true;
		return;
	}
	for (ALight* Light : LightsLinked)
	{
		if (!Light)
		{
			continue;
		}
		Light->SetActorHiddenInGame(false);
	}
	bLightOn = false;
}

FText AInteractableLightSwitch::GetInteractionText_Implementation() const
{
	return bLightOn ? FText::FromString("Turn On Light") : FText::FromString("Turn Off Light");
}

// Called every frame
void AInteractableLightSwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

