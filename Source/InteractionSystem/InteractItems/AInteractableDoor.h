// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interaction/UInteractableInterface.h"
#include "Components/TimelineComponent.h"
#include "AInteractableDoor.generated.h"

UCLASS()
class INTERACTIONSYSTEM_API AAInteractableDoor : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* FrameLeft;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* FrameRight;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* FrameTop;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Door;
	
public:	
	// Sets default values for this actor's properties
	AAInteractableDoor();
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;;
	FTimeline DoorTimeline;
	UFUNCTION(BlueprintCallable, Category = "Door|Interaction")
	void ToggleDoor();
	UFUNCTION(BlueprintCallable, Category = "Door|Interaction")
	void UnlockDoor();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, Category = "Door|Animation")
	UCurveFloat* DoorCurve;
	UPROPERTY(EditAnywhere, Category = "Door|Interaction")
	bool bIsLocked;
	UPROPERTY(EditAnywhere, Category = "Door|Interaction")
	FText InteractionText;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION()
	void DoorTimelineUpdate(float Value);
	bool bIsOpen;
};
