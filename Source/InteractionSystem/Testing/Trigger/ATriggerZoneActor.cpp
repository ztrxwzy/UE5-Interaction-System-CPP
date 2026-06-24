// Fill out your copyright notice in the Description page of Project Settings.


#include "Testing/Trigger/ATriggerZoneActor.h"

// Sets default values
AATriggerZoneActor::AATriggerZoneActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AATriggerZoneActor::OnBeginOverlap);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AATriggerZoneActor::OnEndOverlap);
}

// Called when the game starts or when spawned
void AATriggerZoneActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AATriggerZoneActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AATriggerZoneActor::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComponent, 
	int32 OtherBodyIndex,
	bool bFromSweep, 
	const FHitResult& SweepResult)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FString::Printf(TEXT("Player entered zone. Actor: %s"), *OtherActor->GetName())
		);
	}
}

void AATriggerZoneActor::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FString::Printf(TEXT("Player left zone. Actor: %s"), *OtherActor->GetName())
			);
	}
}

