// Fill out your copyright notice in the Description page of Project Settings.
#include "Pickup.h"

// Include the full character header.
#include "MazeCharacter.h"

// Sets default values - CONSTRUCTOR-  This runs when Unreal creates a Pickup object.
APickup::APickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Create the collision component and set it as the root component
	// "PickupCollision" is the name Unreal uses for this component.
	PickupCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("PickupCollision"));

	// Set the collision component as the root component - the root is the main component that other components attach to.
	SetRootComponent(PickupCollision);

	// COLLISION SETTINGS -QueryOnly means the box detects overlaps and collision queries but does not physically block anything.
	PickupCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	// Start by ignoring all collision channels.This prevents the pickup from responding to things we do not want it to detect.
	PickupCollision->SetCollisionResponseToAllChannels(ECR_Ignore);

	// Tell the box to overlap objects on the Pawn channel. The player character normally uses the Pawn channel.
	PickupCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// Allow Unreal to generate overlap events for this component. Without this my overlap function may never be called.
	PickupCollision->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void APickup::BeginPlay()
{
	// Run the parent Actor's BeginPlay first.
	Super::BeginPlay();

	// CONNECT THE OVERLAP EVENT
	// When something enters PickupCollision Unreal will call APickup::OnOverlapBegin.
	PickupCollision->OnComponentBeginOverlap.AddDynamic(this,&APickup::OnOverlapBegin);
	
}

// OVERLAP FUNCTION
// Unreal calls this when another Actor enters our collision box.
void APickup::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
	{
		// CHECK WHO OVERLAPPED THE PICKUP
		// If it is Player points to that character. If it is not  Player will be nullptr (nothing).
		AMazeCharacter* Player = Cast<AMazeCharacter>(OtherActor);

		// Only continue if the Actor was a valid player character.
		if (Player)
		{
			// STEP 1: APPLY THE PICKUP EFFECT
			// Call Apply and pass in the player we detected - The child pickup decides what this does.
			Apply(Player);

			// STEP 2: DESTROY THE PICKUP
			DestroySelf();
		}
}

// DESTROY FUNCTION - This removes this pickup Actor from the game.
void APickup::DestroySelf()
{
	Destroy();
}