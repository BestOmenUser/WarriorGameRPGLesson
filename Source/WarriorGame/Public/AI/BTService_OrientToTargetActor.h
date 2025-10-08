// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_OrientToTargetActor.generated.h"

/**
 * 
 */
UCLASS()
class WARRIORGAME_API UBTService_OrientToTargetActor : public UBTService
{
	GENERATED_BODY()


	UBTService_OrientToTargetActor();

	//~ Begin UBTNode Interface
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	//~ End UBTNode Interface

	//~ Begin UBTNode Interface
	virtual FString GetStaticDescription() const override;
	//~ End UBTNode Interface

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;


	
	UPROPERTY(EditAnywhere,Category="Targer")
	FBlackboardKeySelector InTargetActorKey;

	UPROPERTY(EditAnywhere,Category="Targer")
	float RotationInterpSpeed;
};
