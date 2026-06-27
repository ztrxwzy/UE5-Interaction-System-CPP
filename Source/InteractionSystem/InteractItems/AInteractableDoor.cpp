// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractItems/AInteractableDoor.h"

// Sets default values
AAInteractableDoor::AAInteractableDoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(FName("Root"));
	RootComponent = Root;
	FrameLeft = CreateDefaultSubobject<UStaticMeshComponent>(FName("Cube"));
	FrameLeft->SetupAttachment(Root);
	FrameLeft->SetRelativeLocation(FVector::ZeroVector);
	FrameRight = CreateDefaultSubobject<UStaticMeshComponent>(FName("Cube1"));
	FrameRight->SetupAttachment(Root);
	FrameRight->SetRelativeLocation(FVector::ZeroVector);
	FrameTop = CreateDefaultSubobject<UStaticMeshComponent>(FName("Cube2"));
	FrameTop->SetupAttachment(Root);
	FrameTop->SetRelativeLocation(FVector::ZeroVector);
	Door = CreateDefaultSubobject<UStaticMeshComponent>(FName("Door"));
	Door->SetupAttachment(Root);
	Door->SetRelativeLocation(FVector::ZeroVector);
	
}

// Called when the game starts or when spawned
void AAInteractableDoor::BeginPlay()
{
	Super::BeginPlay();
	FOnTimelineFloat TimelineUpdate;
	TimelineUpdate.BindUFunction(this , FName("DoorTimelineUpdate"));
	
	DoorTimeline.AddInterpFloat(DoorCurve, TimelineUpdate);
}

// Called every frame
void AAInteractableDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DoorTimeline.TickTimeline(DeltaTime);
}

void AAInteractableDoor::Interact_Implementation(AActor* Interactor)
{
	IInteractableInterface::Interact_Implementation(Interactor);
	if (bIsLocked)
	{
		return;
	}
	ToggleDoor();
}

FText AAInteractableDoor::GetInteractionText_Implementation() const
{
	if (bIsLocked)
	{
		return InteractionText;
	}
	return bIsOpen ? FText::FromString("Close Door") : FText::FromString("Open Door");
}

void AAInteractableDoor::DoorTimelineUpdate(float Value)
{
	float NewYaw = FMath::Lerp(0,90,Value);
	FRotator NewRotation = FRotator(0,NewYaw,0);
	Door->SetRelativeRotation(NewRotation);
}


void AAInteractableDoor::ToggleDoor()
{
	if (!bIsOpen)
	{
		DoorTimeline.Play();
		bIsOpen = true;
	}
	else
	{
		DoorTimeline.Reverse();
		bIsOpen = false;
	}
}

void AAInteractableDoor::UnlockDoor()
{
	bIsLocked = false;
}


