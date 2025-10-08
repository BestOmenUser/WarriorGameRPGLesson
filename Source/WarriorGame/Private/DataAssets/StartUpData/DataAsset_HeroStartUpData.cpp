// LYQ All Rights Reserved


#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/WarriorGameplayAbility.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "WarriorTypes/WarriorStructTypes.h"
#include"AbilitySystem/Abilities/WarriorHeroGameplayAbility.h"

void UDataAsset_HeroStartUpData::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* InASCToGive,
	int32 AppleLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, AppleLevel);

	for (const FWarriorHeroAbilitySet& AbilitySet: HeroStartUpAbilitySets)
	{
		if (!AbilitySet.IsValid()) continue;

		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);

		AbilitySpec.SourceObject=InASCToGive->GetAvatarActor();
		AbilitySpec.Level=AppleLevel;
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);
		
		InASCToGive->GiveAbility(AbilitySpec);
	}
}
