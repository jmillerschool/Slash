// Fill out your copyright notice in the Description page of Project Settings.
#include "SpeedPickup.h"
#include "MazeCharacter.h"

// Sets default values
ASpeedPickup::ASpeedPickup()
{
	//this pickup does not need to run code every frame.
	PrimaryActorTick.bCanEverTick = false;

}

// Apply the speed pickup effect to the overlapping player.
void ASpeedPickup::Apply(AMazeCharacter* Player)
{
	// Check that the player pointer is valid.
	if (Player)
	{
		// Call the player's SpeedBoost function. Pass the speed multiplier stored in this pickup.
		Player->SpeedBoost(_speedMultiplier);

		// Test: display how much speed was boosted and the new total.
		UE_LOG(LogTemp, Log, TEXT("Player speed boosted by a multiplier of %f."), _speedMultiplier);
	}
}
