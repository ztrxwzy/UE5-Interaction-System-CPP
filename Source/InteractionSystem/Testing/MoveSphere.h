// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MoveSphere.generated.h"

UCLASS()
class INTERACTIONSYSTEM_API AMoveSphere : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Sphere;
	
public:	
	// Sets default values for this actor's properties
	AMoveSphere();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	FVector Distance;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MovementVelocity = 13.f;
	
	FVector LocationA;
	FVector LocationB;
	bool bIsMovingtoB;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
