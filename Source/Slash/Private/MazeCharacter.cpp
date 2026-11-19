// Fill out your copyright notice in the Description page of Project Settings.
#include "MazeCharacter.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
AMazeCharacter::AMazeCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMazeCharacter::BeginPlay()
{
	Super::BeginPlay();
	_currentHealth = maxHealth;
}

// Called every frame
void AMazeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMazeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

// Handles damage received by the character
void AMazeCharacter::Die()
{
    // test
    UE_LOG(LogTemp, Warning, TEXT("DIE FUNCTION WAS CALLED"));

    // Disable character movement.
    GetCharacterMovement()->DisableMovement();

    // Check that the death montage and mesh exist.
    if (DeathMontage && GetMesh())
    {
		// Get the animation instance from the character's mesh.
        UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		// Check that the animation instance exists.
        if (AnimInstance)
        {
            // Create a notification for when the montage ends.
            FOnMontageEnded MontageEnded;

            // Call HoldDeathPose when the montage finishes.
            MontageEnded.BindLambda([this](UAnimMontage* Montage, bool bInterrupted)
            {
                // test
                UE_LOG(LogTemp, Warning, TEXT("DEATH MONTAGE ENDED"));

                UE_LOG(LogTemp, Warning, TEXT("MONTAGE INTERRUPTED: %s"),
                    bInterrupted ? TEXT("TRUE") : TEXT("FALSE"));

				// If the montage was not interrupted, hold the death pose.
                if (!bInterrupted)
                {						
                    Destroy();
                }
            });
            // Play the death animation.
            AnimInstance->Montage_Play(DeathMontage);

            // Register the notification after playing the montage.
            AnimInstance->Montage_SetEndDelegate(
                MontageEnded,
                DeathMontage
            );                       

            // test
            UE_LOG(LogTemp, Warning, TEXT("DEATH MONTAGE PLAY RESULT: %f"),
                AnimInstance->Montage_IsPlaying(DeathMontage) ? 1.0f : 0.0f);
        }
    }
}

// Called when the character takes damage and dies
void AMazeCharacter::HoldDeathPose()
{
	//test 
    UE_LOG(LogTemp, Warning, TEXT("HOLD DEATH POSE WAS CALLED"));

	// Pause the character's animations to hold the death pose.
    if (GetMesh())
    {
		// test
        GetMesh()->bPauseAnims = true;
    }
}

// Handles damage received by the character
float AMazeCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    // Do not allow damage after the character has died.
    if (bIsDead)
    {
        return 0.0f;
    }

	// test
    UE_LOG(LogTemp, Warning, TEXT("TAKEDAMAGE WAS CALLED"));

    // Subtract the damage amount from current health.
    _currentHealth -= DamageAmount;

    //test
    UE_LOG(LogTemp, Log, TEXT("Player took %f damage. Current health: %f"),
        DamageAmount, _currentHealth);

    // Check whether health has reached zero.
    if (_currentHealth <= 0.0f)
    {
        bIsDead = true;
        Die();
    }

    return DamageAmount;
}