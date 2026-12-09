// Fill out your copyright notice in the Description page of Project Settings.
#include "HealthPickup.h"
#include "MazeCharacter.h"

// Sets default values - Constructor
AHealthPickup::AHealthPickup()
{
	// This pickup does not need to run code every frame.
	PrimaryActorTick.bCanEverTick = false;

}

// Apply the health pickup effect to the overlapping player.
void AHealthPickup::Apply(AMazeCharacter* Player)
{
    // Check that the player pointer is valid.
    if (Player)
    {
        // Call the player's Heal function. Pass the amount of health stored in this pickup.
        Player->Heal(_healthAmount);

        // Test: display how much health was restored and the new total.
        UE_LOG(LogTemp, Log, TEXT("Player healed %f health. Current health: %f"),
            _healthAmount, Player->GetHealth());
    }
}
