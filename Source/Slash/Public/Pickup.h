// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Pickup.generated.h"

// Forward declaration - tells that there is a class called AMazeCharacter, but we don't need to include its header here. 
// This is useful to avoid circular dependencies and reduce compile times.
class AMazeCharacter;


// UCLASS tells Unreal's reflection system about this class.
// Abstract means we do not intend to create a plain Pickup by itself.
// Child classes, such as HealthPickup, will provide the actual effect.
UCLASS(Abstract)
class SLASH_API APickup : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties using the constructor.
	APickup();	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Collision component for the pickup, This is the box that detects the player.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Components")
		UBoxComponent* PickupCollision;

	// OVERLAP EVENT -  Unreal calls this function when another actor enters the box.
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent, // Our pickup's collision box.
		AActor* OtherActor,                        // The Actor entering the box.
		UPrimitiveComponent* OtherComp,            // The overlapping Actor's component.
		int32 OtherBodyIndex,                      // Which physics body was involved.
		bool bFromSweep,                           // Was this caused by swept movement?
		const FHitResult& SweepResult              // Additional collision information.
	);


	// APPLY PICKUP EFFECT - Each child pickup supplies its own effect.
	// Virtual means a child class can provide its own version. PURE_VIRTUAL means the parent class does not provide
	virtual void Apply(AMazeCharacter* Player) PURE_VIRTUAL(APickup::Apply, );


	// DESTROY PICKUP
	void DestroySelf();

};	
