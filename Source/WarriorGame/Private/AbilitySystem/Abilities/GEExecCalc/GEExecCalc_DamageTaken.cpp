// LYQ All Rights Reserved




#include "AbilitySystem/Abilities/GEExecCalc/GEExecCalc_DamageTaken.h"

#include "WarriorDebugHelper.h"
#include "WarriorGameplayTags.h"
#include"AbilitySystem/WarriorAttributeSet.h"
#include "Windows/AllowWindowsPlatformTypes.h"


struct FWarriorDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DefensePower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DamageTaken)
	FWarriorDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,
			AttackPower,Source,false
			)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,
			DefensePower,Target,false
			)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,
			DamageTaken ,Target,false
			)
	}
};





static const FWarriorDamageCapture& GetWarriorDamageCapture()
{
	static FWarriorDamageCapture WarriorDamageCapture;
	return WarriorDamageCapture;
}

UGEExecCalc_DamageTaken::UGEExecCalc_DamageTaken()
{
	/* Slow Way of Doing Capture */
	// FProperty* AttackPowerProperty = FindFieldChecked<FProperty>(
	// 	UWarriorAttributeSet::StaticClass(),
	// 	GET_MEMBER_NAME_CHECKED(UWarriorAttributeSet,AttackPower)
	// 	);
	//
	// FGameplayEffectAttributeCaptureDefinition AttackPowerCaptureDefinition(
	// 	AttackPowerProperty,
	// 	EGameplayEffectAttributeCaptureSource::Source,
	// 	false
	// 	);

	//RelevantAttributesToCapture.Add(AttackPowerCaptureDefinition);
	

	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DefensePowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DamageTakenDef);
	
}



void UGEExecCalc_DamageTaken::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{

	const FGameplayEffectSpec& EffectSpec = ExecutionParams.GetOwningSpec();

	// EffectSpec.GetContext().GetSourceObject();
	// EffectSpec.GetContext().GetAbility();
	// EffectSpec.GetContext().GetInstigator();
	// EffectSpec.GetContext().GetEffectCauser();
	
	FAggregatorEvaluateParameters EvaluateParams;
	EvaluateParams.SourceTags=EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParams.TargetTags=EffectSpec.CapturedTargetTags.GetAggregatedTags();

	float SourceAttackPower =0.f;
	
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().AttackPowerDef,
		EvaluateParams,SourceAttackPower);

	float BaseDamage=0.f;
	int32 UsedLightAttackComboCount=0;
	int32 UsedHeavyAttackComboCount=0;
	
	for (const TPair<FGameplayTag,float>& TagMagnitude:EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Shared_SetByCaller_BaseDamage))
		{
			BaseDamage=TagMagnitude.Value;
		}
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Player_SetByCaller_AttackType_Light))
		{
			UsedLightAttackComboCount=TagMagnitude.Value;
		}
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Player_SetByCaller_AttackType_Heavy))
		{
			UsedHeavyAttackComboCount=TagMagnitude.Value;
		}
	}
	
	float TargetDefensePower =0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().DefensePowerDef,
		EvaluateParams,TargetDefensePower);
	 Debug::Print(TEXT("BaseDamage"),BaseDamage);
	// Debug::Print(TEXT("UsedLightAttackComboCount"),UsedLightAttackComboCount);
	// Debug::Print(TEXT("UsedHeavyAttackComboCount"),UsedHeavyAttackComboCount);
	if (UsedLightAttackComboCount!=0)
	{
		const float DamageIncreasePercentLight =(UsedLightAttackComboCount-1)*0.05+1.f;
		BaseDamage*=DamageIncreasePercentLight;
		// Debug::Print(TEXT("ScaledBaseDamageLight"),BaseDamage);
	}

	if (UsedHeavyAttackComboCount!=0)
	{
		const float DamageIncreasePercentHeavy=UsedHeavyAttackComboCount*0.15+1.f;
		BaseDamage*=DamageIncreasePercentHeavy;
		// Debug::Print(TEXT("ScaledBaseDamageHeavy"),BaseDamage);
	}

	const float FinalDamageDone=BaseDamage*SourceAttackPower/TargetDefensePower;

	if (FinalDamageDone>0.f)
	{
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			GetWarriorDamageCapture().DamageTakenProperty,
			EGameplayModOp::Override,
			FinalDamageDone));
	}

	 Debug::Print(TEXT("FinalDamage"),FinalDamageDone);
}
