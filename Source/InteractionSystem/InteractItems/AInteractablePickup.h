// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AInteractableDoor.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interaction/UInteractableInterface.h"
#include "AInteractablePickup.generated.h"

UCLASS()
class INTERACTIONSYSTEM_API AAInteractablePickup : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAInteractablePickup();

protected:
	UPROPERTY(EditAnywhere, Category = "Interactable Item|Target")
	AAInteractableDoor* TargetDoor;
	UPROPERTY(EditAnywhere, Category = "Interactable Item|Target")
	FText InteractionText;
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

};
