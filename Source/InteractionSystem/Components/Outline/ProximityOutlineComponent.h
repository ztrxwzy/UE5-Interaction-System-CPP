// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/BoxComponent.h"
#include "ProximityOutlineComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INTERACTIONSYSTEM_API UProximityOutlineComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this component's properties
	UProximityOutlineComponent();
	virtual void BeginPlay() override;
protected:
	UPROPERTY()
	UBoxComponent* BoxTrigger;
	UPROPERTY()
	UStaticMeshComponent* MeshToHighlight;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Interaction Highlight")
	UMaterialInterface* OverlayMaterial;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Interaction Highlight")
	FName HighlightMeshTag = FName("Highlight");
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Interaction Highlight")
	FName TriggerBoxTag = FName("HighlightTrigger");
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherOverlappedComponent, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherOverlappedComponent, int32 OtherBodyIndex);
	
private:
	void FindMeshToHighlight();
	void FindBoxTrigger();
};
