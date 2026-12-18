// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
class UAnimMontage;
class UUserWidget;
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "MazeCharacter.generated.h"

UCLASS()
class SLASH_API AMazeCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMazeCharacter();

	// Maximum health the player can have
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float maxHealth = 100.0f;

	// set the current health of the player and add montage for death animation
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* DeathMontage;

protected:
	// Player's current health
	float _currentHealth;

	// Tracks whether the character has died
	bool bIsDead = false;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Handles damage received by the character
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	// Handles what happens when health reaches zero
	void Die();

	// Called when the character takes damage and dies
	void HoldDeathPose();

	// Increases the player's health by the amount provided.
	void Heal(float healAmount);

	// Returns the player's current health.
	UFUNCTION(BlueprintCallable, Category = "Health")
	float GetHealth() const;

	// function to apply a speed boost to the player character
	void SpeedBoost(float speedMultiplier);

	// var for the players normal waking speed, used to reset the speed after a boost
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float normalWalkSpeed = 600.0f;

	// var for the maximum allowed speed boost multiplier, used to limit the speed boost effect
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float maxSpeedMultiplier = 2.0f;

	// set a timer handle to manage the duration of the speed boost effect
	FTimerHandle SpeedBoostTimerHandle;

	// set a timer handle to manage the countdown for the speed boost effect
	FTimerHandle SpeedCountdownTimerHandle;

	// function that the timer will call to reset the player's speed back to normal after the speed boost duration ends
	void ResetSpeed();

	// Function to log the remaining time for the speed boost countdown
	void LogSpeedTimeRemaining();

	// Widget displayed when the player dies.
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

private:
	UPROPERTY(EditAnywhere)
		UNiagaraSystem* _stunSystem;

	UFUNCTION(BlueprintCallable)
		void ActivateStunParticleSystem();
};
