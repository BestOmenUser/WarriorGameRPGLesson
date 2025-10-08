// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/WarriorBaseAnimInstance.h"
#include "WarriorCharacterAnim.generated.h"
class AWarriorBaseCharacter;
class UWarriorBaseAnimInstance;
class UCharacterMovementComponent;
/**
 * 
 */
UCLASS()
class WARRIORGAME_API UWarriorCharacterAnim : public UWarriorBaseAnimInstance
{
	GENERATED_BODY()
public:
	virtual  void NativeInitializeAnimation() override;

	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	

protected:
	UPROPERTY()
	AWarriorBaseCharacter* OwningCharacter;

	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="AnimData|LomotionData")
	float GroundSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="AnimData|LomotionData")
	bool bHasAcceleration;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="AnimData|LomotionData")
	float LocomotionDirection;
};
