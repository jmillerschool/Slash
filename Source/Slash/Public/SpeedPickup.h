// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pickup.h"
#include "SpeedPickup.generated.h"

// Forward declaration of the AMazeCharacter class 
class AMazeCharacter;

UCLASS()
class SLASH_API ASpeedPickup : public APickup

{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpeedPickup();

protected:
	// Registers the variable to be editable in the Unreal Editor, allowing designers to set the speed multiplier for this pickup.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Speed")
	float _speedMultiplier = 2.0f; // Default speed multiplier

	//call the Apply function when the player overlaps with the pickup
	virtual void Apply(AMazeCharacter* Player) override;



};
