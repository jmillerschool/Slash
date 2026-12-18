#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SlashSaveGame.generated.h"

// Save Game class stores player progress and audio settings.
UCLASS()
class SLASH_API USlashSaveGame : public USaveGame
{
    GENERATED_BODY()

public:

    // Stores the furthest level the player has unlocked.
    // Level 1 is unlocked by default.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progress")
    int32 FurthestLevelUnlocked = 1;


    // Stores the Master Volume setting (0.0 = muted, 1.0 = full volume).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    float MasterVolume = 1.0f;


    // Stores the Music Volume setting (0.0 = muted, 1.0 = full volume).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    float MusicVolume = 1.0f;


    // Stores the Sound Effects Volume setting (0.0 = muted, 1.0 = full volume).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    float SFXVolume = 1.0f;
};
