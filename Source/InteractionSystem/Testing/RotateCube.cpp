// Fill out your copyright notice in the Description page of Project Settings.


#include "Testing/RotateCube.h"

// Sets default values
ARotateCube::ARotateCube()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Cube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube"));
	RootComponent = Cube;
}

// Called when the game starts or when spawned
void ARotateCube::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ARotateCube::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddActorLocalRotation(FRotator(0.0f, RotationDegrees * DeltaTime, 0.0f));
}

