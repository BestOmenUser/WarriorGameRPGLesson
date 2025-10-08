// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WarriorBaseGameMode.generated.h"

/**
 * 
 */


enum class EWarriorGameDifficulty : uint8;

UCLASS()
class WARRIORGAME_API AWarriorBaseGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWarriorBaseGameMode();

protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Game Settings")
	EWarriorGameDifficulty CurrentGameDifficulty;

public:
	FORCEINLINE EWarriorGameDifficulty GetCurrentGameDifficulty() const {return CurrentGameDifficulty;};
};
