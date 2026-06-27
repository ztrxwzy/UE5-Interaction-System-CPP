// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AInteractableDoor.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interaction/UInteractableInterface.h"
#include "AInteractableButton.generated.h"

UCLASS()
class INTERACTIONSYSTEM_API AAInteractableButton : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Button;
public:	
	// Sets default values for this actor's properties
	AAInteractableButton();
	UPROPERTY(EditAnywhere, Category = "Button|Target")
	AAInteractableDoor* TargetDoor;
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

};
