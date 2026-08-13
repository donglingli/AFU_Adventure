#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "UMMC_DamageCalc.generated.h"

UCLASS()
class UMMC_DamageCalc : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	UMMC_DamageCalc();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
private:
	FGameplayEffectAttributeCaptureDefinition AttackPowerDef;
	FGameplayEffectAttributeCaptureDefinition DefensePowerDef;
};
