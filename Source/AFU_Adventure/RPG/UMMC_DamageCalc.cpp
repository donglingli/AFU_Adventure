
#include "UMMC_DamageCalc.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemInterface.h"
#include "UAFUAttributeSet.h"

UMMC_DamageCalc::UMMC_DamageCalc()
{
	//捕获攻击方的AttackPower
	AttackPowerDef.AttributeToCapture = UAFUAttributeSet::GetAttackPowerAttribute();
	AttackPowerDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;
	AttackPowerDef.bSnapshot = false;
	
	//捕获受击方的DefensePower
	DefensePowerDef.AttributeToCapture = UAFUAttributeSet::GetDefensePowerAttribute();
	DefensePowerDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	DefensePowerDef.bSnapshot = false;
	
	RelevantAttributesToCapture.Add(AttackPowerDef);
	RelevantAttributesToCapture.Add(DefensePowerDef);
}

float UMMC_DamageCalc::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	FAggregatorEvaluateParameters EvalParams;
	
	float AttackPower = 0.0f;
	GetCapturedAttributeMagnitude(AttackPowerDef, Spec, EvalParams, AttackPower);
	
	float DefensePower = 0.0f;
	GetCapturedAttributeMagnitude(DefensePowerDef, Spec, EvalParams, DefensePower);
	
	//伤害公式计算
	float Damage = AttackPower - DefensePower;
	if (Damage < 1.0f)
	{
		Damage = 1.0f;
	}
	
	const FGameplayTagContainer& AssetTags = Spec.Def->InheritableGameplayEffectTags.CombinedTags;
	if (AssetTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Damage.Physical"))))
	{
		UE_LOG(LogTemp, Log, TEXT("[MMC] 物理伤害：%.1f"), Damage);
	}
	return -Damage;
}
