// Fill out your copyright notice in the Description page of Project Settings.


#include "RPG/UAFUAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

void UAFUAbilitySystemComponent::ActivateAbilityByTag(FGameplayTagContainer AbilityTag)
{
	if (!AbilityTag.IsValid())
	{
		return;
	}
	
	TryActivateAbilitiesByTag(AbilityTag);
}
