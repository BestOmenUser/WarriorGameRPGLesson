// LYQ All Rights Reserved


#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "WarriorGame/Public/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "WarriorGame/Public/AbilitySystem/Abilities/WarriorGameplayAbility.h"
void UDataAsset_StartUpDataBase::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* InASCToGive,
	int32 AppleLevel)
{
	check(InASCToGive);

	GrantAbilities(ActivateOnGivenAbilities,InASCToGive,AppleLevel);
	GrantAbilities(ReactiveAbilities,InASCToGive,AppleLevel);

	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& EffectClass:StartUpGameplayEffects)
		{
			if (!EffectClass) continue;

			UGameplayEffect* EffectCDO=EffectClass->GetDefaultObject<UGameplayEffect>(); 
			InASCToGive->ApplyGameplayEffectToSelf(EffectCDO,AppleLevel,InASCToGive->MakeEffectContext());
		}
	}
	
}

void UDataAsset_StartUpDataBase::GrantAbilities(const TArray<TSubclassOf<UWarriorGameplayAbility>>& InAbilitiesToGive,UWarriorAbilitySystemComponent* InASCToGive, int32 AppleLevel)
{
	if (InAbilitiesToGive.IsEmpty())
	{
		return;
	}

	for (const TSubclassOf<UWarriorGameplayAbility>& Ability:InAbilitiesToGive)
	{
		if (!Ability) continue;
		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject=InASCToGive->GetAvatarActor();
		AbilitySpec.Level=AppleLevel;
		InASCToGive->GiveAbility(AbilitySpec);
	}
	
}
