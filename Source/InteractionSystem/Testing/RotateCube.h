// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotateCube.generated.h"

UCLASS()
class INTERACTIONSYSTEM_API ARotateCube : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARotateCube();
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Components")
	UStaticMeshComponent* Cube;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Rotation")
	float RotationDegrees;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
