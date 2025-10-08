// LYQ All Rights Reserved


#include "AnimInstances/WarriorCharacterAnim.h"
#include "Characters/WarriorBaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"
#include "WarriorDebugHelper.h"

void UWarriorCharacterAnim::NativeInitializeAnimation()
{
	OwningCharacter=Cast<AWarriorBaseCharacter>(TryGetPawnOwner());

	if (OwningCharacter)
	{
		OwningMovementComponent=OwningCharacter->GetCharacterMovement();
		
	}
}

void UWarriorCharacterAnim::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter||!OwningMovementComponent)
	{
		return;
	}
	GroundSpeed=OwningCharacter->GetVelocity().Size2D();

	bHasAcceleration=OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D()>0.f;

	
	
	LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(OwningCharacter->GetVelocity(),
		OwningCharacter->GetActorRotation());



}
