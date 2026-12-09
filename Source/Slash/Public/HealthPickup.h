// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pickup.h"
#include "HealthPickup.generated.h"

// Forward declaration of the AMazeCharacter class 
class AMazeCharacter;

UCLASS()
class SLASH_API AHealthPickup : public APickup
{
	GENERATED_BODY()
	
	public:	
		// Sets default values for this actor's properties
		AHealthPickup();

	protected:
		// Registers the variable to be editable in the Unreal Editor, allowing designers to set the amount of health restored by this pickup.
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
		float _healthAmount = 25.0f; // Default health amount to restore
	

		//call the Apply function when the player overlaps with the pickup
		virtual void Apply(AMazeCharacter* Player) override;

};
