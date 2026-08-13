#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "UAFUGameplayAbility.generated.h"

UCLASS()
class UAFUGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	//伤害GE类引用，蓝图中配置
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
