// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "UAFUAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class AFU_ADVENTURE_API UAFUAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "GAS")
	void ActivateAbilityByTag(FGameplayTagContainer AbilityTag);
};
