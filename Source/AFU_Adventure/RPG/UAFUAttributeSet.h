// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "UAFUAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class AFU_ADVENTURE_API UAFUAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UAFUAttributeSet();
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "GAS|Attributes")
	FGameplayAttributeData Health;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(Health);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, Health);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "GAS|Attributes")
	FGameplayAttributeData MaxHealth;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(MaxHealth);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, MaxHealth);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "GAS|Attributes")
	FGameplayAttributeData Mana;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(Mana);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, Mana);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "GAS|Attributes")
	FGameplayAttributeData MaxMana;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(MaxMana);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, MaxMana);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_AttackPower, Category = "GAS|Attributes")
	FGameplayAttributeData AttackPower;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(AttackPower);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, AttackPower);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_DefensePower, Category = "GAS|Attributes")
	FGameplayAttributeData DefensePower;
	GAMEPLAYATTRIBUTE_VALUE_INITTER(DefensePower);
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UAFUAttributeSet, DefensePower);

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
protected:
	UFUNCTION()
	virtual void OnRep_Health() {};
	
	UFUNCTION()
	virtual void OnRep_MaxHealth() {};
	
	UFUNCTION()
	virtual void OnRep_Mana() {};
	
	UFUNCTION()
	virtual void OnRep_MaxMana() {};
	
	UFUNCTION()
	virtual void OnRep_AttackPower() {};
	
	UFUNCTION()
	virtual void OnRep_DefensePower() {};
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
};
