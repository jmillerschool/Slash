// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Item.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#define DRAW_SPHERE(Location) if (GetWorld()) DrawDebugSphere(GetWorld(), Location, 24.f, 24, FColor::Green, true);

// Sets default values
AItem::AItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("This is BeginPlay from C++"));

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 60.0f, FColor::Cyan, FString("Item OnScreen Debug Message from C++"));
	}

	// get the world that this actor is in
	UWorld* World = GetWorld();

	// check if the world exists and log its name
	if (World)
	{
		FVector Location = GetActorLocation();

		// draw the debug sphere at the actor's location
		// Worldis a pointer to the world, Location is the position of the actor,
		// 24.f is the radius of the sphere, 24 is the number of segments, 
		// FColor::Blue is the color of the sphere, false means it will not be persistent, 
		// and 30.f means last for 30 seconds
		//DrawDebugSphere(World, Location, 24.f, 24, FColor::Blue, false, 30.f);

		DRAW_SPHERE(Location)
	}		
}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UE_LOG(LogTemp, Warning, TEXT("DeltaTime: %f"), DeltaTime);

}

