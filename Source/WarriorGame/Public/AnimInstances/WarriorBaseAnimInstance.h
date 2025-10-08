// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "WarriorBaseAnimInstance.generated.h"
class AWarriorBaseAnimInstance;

struct FGameplayTag;
/**
 * 
 */
UCLASS()
class WARRIORGAME_API UWarriorBaseAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
		
protected:
	UFUNCTION(BlueprintPure,meta=(BlueprintThreadSafe))
	bool DoesOwnerHaveTag(FGameplayTag TagToCheck) const;

};
