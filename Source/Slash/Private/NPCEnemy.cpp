// Fill out your copyright notice in the Description page of Project Settings.


#include "NPCEnemy.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ANPCEnemy::ANPCEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ANPCEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANPCEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANPCEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

// Function to detect when the NPC is hit
void ANPCEnemy::DetectHit()
{
	UE_LOG(LogTemp, Warning, TEXT("NPC DETECT HIT WAS CALLED"));

	// Get the player character (assuming it's the first player pawn)
    AActor* Player = UGameplayStatics::GetPlayerPawn(this, 0);

	// Apply damage to the player if they exist
    if (Player)
    {
		// Apply 10 damage to the player. 
        // UGameplayStatics::ApplyDamage is a built-in Unreal Engine function that handles applying damage to actors.
        UGameplayStatics::ApplyDamage(
            Player,
            10.0f,
            GetController(),
            this,
            nullptr
        );

        UE_LOG(LogTemp, Warning, TEXT("NPC APPLIED 10 DAMAGE"));
    }
}