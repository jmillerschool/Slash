// Fill out your copyright notice in the Description page of Project Settings.
#include "MazeCharacter.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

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

                if (!bInterrupted)
                {
                    // Get the player controller.
                    APlayerController* PlayerController =
                        Cast<APlayerController>(GetController());

                    // Show the Game Over widget.
                    if (PlayerController && GameOverWidgetClass)
                    {
                        UUserWidget* GameOverWidget =
                            CreateWidget<UUserWidget>(
                                PlayerController,
                                GameOverWidgetClass
                            );

                        if (GameOverWidget)
                        {
                            GameOverWidget->AddToViewport();

                            PlayerController->bShowMouseCursor = true;

                            FInputModeUIOnly InputMode;
                            InputMode.SetWidgetToFocus(GameOverWidget->TakeWidget());
                            PlayerController->SetInputMode(InputMode);

                            // Pause the game.
                            UGameplayStatics::SetGamePaused(
                                GetWorld(), true
                            );
                        }
                    }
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

// Activates the stun particle system when the player is stunned.
void AMazeCharacter::ActivateStunParticleSystem()
{
    if (_stunSystem)
    {
        USceneComponent* AttackComp = GetRootComponent();

        UNiagaraComponent* NiagaraComp =
            UNiagaraFunctionLibrary::SpawnSystemAttached(
                _stunSystem,
                AttackComp,
                NAME_None,
                FVector(0.0f),
                FRotator(0.0f),
                EAttachLocation::KeepRelativeOffset,
                true
            );

        if (NiagaraComp)
        {
            NiagaraComp->Activate();
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Player tried to activate stun system but it is not set."));
    }
}

// Increases the player's health.
void AMazeCharacter::Heal(float healAmount)
{
    // Print a message so we can check that Heal() was called.
    UE_LOG(LogTemp, Warning, TEXT("HEAL WAS CALLED"));

    // Add the healing amount to the player's current health.
    _currentHealth += healAmount;

    // Prevent the player's health from exceeding maximum health.
    if (_currentHealth > maxHealth)
    {
        _currentHealth = maxHealth;
    }
}

// Returns the player's current health.
float AMazeCharacter::GetHealth() const
{
    // sends the current health value back to whoever called the function
    return _currentHealth;
}

// set up the SpeedBoost function to apply a speed boost to the player character
void AMazeCharacter::SpeedBoost(float speedMultiplier)
{
	// Check if the character is valid and not dead.
	if (IsValid(this) && !bIsDead)
	{
		// Get the character's movement component.
		UCharacterMovementComponent* MovementComp = GetCharacterMovement();

		// Check if the movement component is valid.
		if (MovementComp)
		{
			// Calculate the new speed based on the normal walk speed and the provided multiplier.
			float newSpeed = normalWalkSpeed * speedMultiplier;

			// Ensure the new speed does not exceed the maximum allowed speed.
			if (newSpeed > normalWalkSpeed * maxSpeedMultiplier)
			{
				newSpeed = normalWalkSpeed * maxSpeedMultiplier;
			}

			// Set the character's max walk speed to the new speed.
			MovementComp->MaxWalkSpeed = newSpeed;

			// Log the new speed for debugging purposes.
			UE_LOG(LogTemp, Log, TEXT("SpeedBoost applied. New speed: %f"), newSpeed);

			// Set a timer to reset the speed back to normal after 5 seconds.
            GetWorldTimerManager().SetTimer(
                SpeedBoostTimerHandle,        // Which timer to use
                this,                         // Which object owns the function
                &AMazeCharacter::ResetSpeed,  // Function to call
                5.0f,                         // How many seconds to wait
                false)                        // Do not repeat the timer
            ;

            float TimeRemaining = GetWorldTimerManager().GetTimerRemaining(SpeedBoostTimerHandle);

            UE_LOG(LogTemp, Log, TEXT("Speed boost time remaining: %f seconds"), TimeRemaining);

			// set a countdown timer to log the remaining time every second
            GetWorldTimerManager().SetTimer(
                SpeedCountdownTimerHandle,              // Which timer to use
                this,                                   // Which object owns the function
                &AMazeCharacter::LogSpeedTimeRemaining, // Function to call
				1.0f,                                   // How many seconds to wait                
				true                                    // Repeat the timer every second
            );
		}
	}    
}

// Function to reset the player's speed back to normal after the speed boost duration ends
void AMazeCharacter::ResetSpeed()
{
	// Check if the character is valid and not dead.
	if (IsValid(this) && !bIsDead)
	{
		// Get the character's movement component.
		UCharacterMovementComponent* MovementComp = GetCharacterMovement();

		// Check if the movement component is valid.
		if (MovementComp)
		{
			// Reset the character's max walk speed to the normal walk speed.
			MovementComp->MaxWalkSpeed = normalWalkSpeed;

			// Log the reset action for debugging purposes.
			UE_LOG(LogTemp, Log, TEXT("SpeedBoost ended. Speed reset to normal: %f"), normalWalkSpeed);
		}
	}
    // Stop the countdown timer because the speed boost has ended.
    GetWorldTimerManager().ClearTimer(SpeedCountdownTimerHandle);
}

// Function to log the remaining time for the speed boost countdown
void AMazeCharacter::LogSpeedTimeRemaining()
{
    // Check whether the speed boost timer is still running.
    if (GetWorldTimerManager().IsTimerActive(SpeedBoostTimerHandle))
    {
        // Get the time remaining on the speed boost.
        float TimeRemaining = GetWorldTimerManager().GetTimerRemaining(SpeedBoostTimerHandle);

        // test
        UE_LOG(LogTemp, Log,TEXT("Speed boost time remaining: %f seconds"),TimeRemaining);
    }
    else
    {
        // Stop the countdown if the boost timer is no longer active.
        GetWorldTimerManager().ClearTimer(SpeedCountdownTimerHandle);
    }
}