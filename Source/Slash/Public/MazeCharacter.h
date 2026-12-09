// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
class UAnimMontage;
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
	UPROPERTY(EditAnywhere, Category = "Health")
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

	//
	void HoldDeathPose();

	// Increases the player's health by the amount provided.
	void Heal(float healAmount);

	// Returns the player's current health.
	float GetHealth() const;

private:
	UPROPERTY(EditAnywhere)
		UNiagaraSystem* _stunSystem;

	UFUNCTION(BlueprintCallable)
		void ActivateStunParticleSystem();
};
