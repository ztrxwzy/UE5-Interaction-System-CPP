// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Outline/ProximityOutlineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "InteractionSystemCharacter.h"

// Sets default values for this component's properties
UProximityOutlineComponent::UProximityOutlineComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

void UProximityOutlineComponent::BeginPlay()
{
	Super::BeginPlay();
	FindBoxTrigger();
	FindMeshToHighlight();
	if (!BoxTrigger)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProximityOutlineComponent: BoxTrigger is not assigned."));
		return;
	}
	BoxTrigger->OnComponentBeginOverlap.AddDynamic(this, &UProximityOutlineComponent::OnBeginOverlap);
	BoxTrigger->OnComponentEndOverlap.AddDynamic(this, &UProximityOutlineComponent::OnEndOverlap);
}

void UProximityOutlineComponent::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                                UPrimitiveComponent* OtherOverlappedComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AInteractionSystemCharacter* Character = Cast<AInteractionSystemCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1,2.0f, 
			FColor::Green,
			FString::Printf(TEXT("Player entered zone. Actor Highlight is %s"), 
				*MeshToHighlight->GetName()));
	}
	if (!OverlayMaterial)
	{
		return;
	}
	MeshToHighlight->SetOverlayMaterial(OverlayMaterial);
}

void UProximityOutlineComponent::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherOverlappedComponent, int32 OtherBodyIndex)
{
	AInteractionSystemCharacter* Character = Cast<AInteractionSystemCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1,2.0f, 
			FColor::Green,
			FString::Printf(TEXT("Player left zone. Actor Highlight is %s"), 
				*MeshToHighlight->GetName()));
	}
	if (!OverlayMaterial)
	{
		return;
	}
	MeshToHighlight->SetOverlayMaterial(nullptr);
}

void UProximityOutlineComponent::FindMeshToHighlight()
{
	AActor* Owner = GetOwner();
	TArray<UStaticMeshComponent*> StaticMeshes;
	Owner->GetComponents<UStaticMeshComponent>(StaticMeshes);
	for (UStaticMeshComponent* StaticMesh : StaticMeshes)
	{
		if (StaticMesh->ComponentHasTag(HighlightMeshTag))
		{
			MeshToHighlight = StaticMesh;
			return;
		}
	}
}

void UProximityOutlineComponent::FindBoxTrigger()
{
	AActor* Owner = GetOwner();
	TArray<UBoxComponent*> BoxComponents;
	Owner->GetComponents<UBoxComponent>(BoxComponents);
	for (UBoxComponent* BoxComponent : BoxComponents)
	{
		if (BoxComponent->ComponentHasTag(TriggerBoxTag))
		{
			BoxTrigger = BoxComponent;
			return;
		}
	}
}

