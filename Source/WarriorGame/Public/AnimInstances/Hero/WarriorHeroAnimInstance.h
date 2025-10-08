// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/WarriorCharacterAnim.h"
#include "WarriorHeroAnimInstance.generated.h"

class AWarriorBaseCharacter;
class AWarriorHeroCharacter;
/**
 * 
 */
UCLASS()
class WARRIORGAME_API UWarriorHeroAnimInstance : public UWarriorCharacterAnim
{
	GENERATED_BODY()
public:
	virtual  void NativeInitializeAnimation() override;

	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly,Category="AnimData|References")
	AWarriorHeroCharacter* OwningHeroCharacter;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly,Category="AnimData|LomotionData")
	bool bShouldEnterRelaxState;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,Category="AnimData|LomotionData")
	float EnterRelaxStateThreshold=5.f;

	float IdleElapsedTime;
	

};
