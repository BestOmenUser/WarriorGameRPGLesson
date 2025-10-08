// LYQ All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "WarriorTypes/WarriorEnumTypes.h"
#include "WarriorFunctionLibrary.generated.h"


class UWarriorGameInstance;
class UPawnCombatComponent;
struct FScalableFloat;

/**
 * 
 */
UCLASS()
class WARRIORGAME_API UWarriorFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()


public:
	static UWarriorAbilitySystemComponent* NativeGetWarriorASCFromActor(AActor* InActor);
	
	UFUNCTION(BlueprintCallable,Category="Warrior|FunctionLibrary")
	static void AddGameplayTagToActorIfNone(AActor* InActor,FGameplayTag TagToAdd);

	UFUNCTION(BlueprintCallable,Category="Warrior|FunctionLibrary")
	static void RemoveGameplayTagFromActorIfFound(AActor* InActor,FGameplayTag TagToRemove);

	static bool NativeDoesActorHaveTag(AActor* InActor,FGameplayTag TagToCheck);
	
	UFUNCTION(BlueprintCallable, Category = "Warrior|FunctionLibrary", 
		  meta = (DisplayName = "DoesActorHaveTag", ExpandEnumAsExecs = "OutConfirmType"))
	static void BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, 
									EWarriorConfirmType& OutConfirmType);

	
	static UPawnCombatComponent* NativeGetPawnCombatComponentFromActor(AActor* InActor);

	UFUNCTION(BlueprintCallable, Category = "Warrior|FunctionLibrary", meta = (DisplayName = "GetPawnCombatComponentFromActor",ExpandEnumAsExecs="OutValidType"))
	static  UPawnCombatComponent* BP_GetPawnCombatComponentFromActor(AActor* InActor,EWarriorValidType& OutValidType);

	UFUNCTION(BlueprintPure, Category = "WarriorFunctionLibrary")
	static bool IsTargetPawnHostile(APawn* QueryPawn,APawn* TargetPawn);

	UFUNCTION(BlueprintPure, Category = "WarriorFunctionLibrary",meta=(CompactNodeTitle="Get Value At Level"))
	static float GetScalableFloatValueAtLevel(const FScalableFloat& InScalableFloat,float InLevel=1.f);

	UFUNCTION(BlueprintPure, Category = "WarriorFunctionLibrary")
	static FGameplayTag ComputeHitReactDirectionTag(AActor* InAttacker,AActor* InVictim,
		float& OutAngleDifference);

	UFUNCTION(BlueprintPure, Category = "WarriorFunctionLibrary")
	static bool IsValidBlock(AActor* InAttacker,AActor* InDefender);

	UFUNCTION(BlueprintCallable, Category = "WarriorFunctionLibrary")
	static bool ApplyGameplayEffectSpecHandleToTargetActor(AActor* InInstigator,AActor* InTargetActor,const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "WarriorFunctionLibrary",meta=(Latent,WorldContext="WorldContextObject",LatentInfo="LatentInfo",ExpandEnumAsExecs="CountDownInput|CountDownOutput",TotalTime="1.0",UpdateInterval="0.1"))
	static void CountDown(const UObject* WorldContextObject,float TotalTime,float UpdateInterval,
		float& OutRemainingTime,EWarriorCooldownActionInput CountDownInput,
		UPARAM(DisplayName="Output") EWarriorCooldownActionOutput& CountDownOutput,FLatentActionInfo LatentInfo);

	UFUNCTION(BlueprintPure, Category = "WarriorFunctionLibrary",meta=(WorldContext="WorldContextObject"))
	static UWarriorGameInstance* GetWarriorGameInstance(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "WarriorFunctionLibrary",meta=(WorldContext="WorldContextObject"))
	static void ToggleInputMode(const UObject* WorldContextObject,EWarriorInputMode InInputMode);

	UFUNCTION(BlueprintCallable, Category = "WarriorFunctionLibrary")
	static void SaveCurrentGameDifficulty(EWarriorGameDifficulty InGameDifficultyToSave); 

	UFUNCTION(BlueprintCallable, Category = "WarriorFunctionLibrary")
	static bool TryLoadedSavedGameDifficulty(EWarriorGameDifficulty& OutSavedDifficulty);
};
