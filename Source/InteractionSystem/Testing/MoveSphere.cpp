// Fill out your copyright notice in the Description page of Project Settings.


#include "Testing/MoveSphere.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AMoveSphere::AMoveSphere()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Sphere = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sphere"));
	RootComponent = Sphere;
}

// Called when the game starts or when spawned
void AMoveSphere::BeginPlay()
{
	Super::BeginPlay();
	LocationA = GetActorLocation();
	LocationB = Distance + GetActorLocation();
	
}

// Called every frame
void AMoveSphere::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bIsMovingtoB)
	{
		if (FVector::Dist(GetActorLocation(), LocationB) < 5.0f)
		{
			bIsMovingtoB = false;
		}
		FVector LocationC = FMath::VInterpConstantTo(GetActorLocation(), LocationB, DeltaTime, MovementVelocity);
		SetActorLocation(LocationC);
	}
	if (!bIsMovingtoB)
	{
		FVector LocationC = FMath::VInterpConstantTo(GetActorLocation(), LocationA, DeltaTime, MovementVelocity);
		SetActorLocation(LocationC);
		if (FVector::Dist(GetActorLocation(), LocationA) < 5.0f)
		{
			bIsMovingtoB = true;
		}
	}
}

