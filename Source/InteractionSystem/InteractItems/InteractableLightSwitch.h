// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interaction/UInteractableInterface.h"
#include "InteractableLightSwitch.generated.h"

class ALight;
UCLASS()
class INTERACTIONSYSTEM_API AInteractableLightSwitch : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* LightSwitch;
	
public:	
	// Sets default values for this actor's properties
	AInteractableLightSwitch();
	UPROPERTY(EditInstanceOnly,BlueprintReadOnly,Category = "Interaction")
	TArray<ALight*> LightsLinked;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	bool bLightOn;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

};
