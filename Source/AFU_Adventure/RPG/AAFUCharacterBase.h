// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AAFUCharacterBase.generated.h"

class UAFUAttributeComponent;
class UAFUCombatComponent;
class UAFUAbilitySystemComponent;
class UAFUAttributeSet;

/**
 * RPG 角色基类 —— 玩家和怪物的共用抽象
 * 
 * 职责：
 * 1. 组合 AttributeComponent（属性）和 CombatComponent（战斗）
 * 2. 提供受击/死亡通用逻辑
 * 3. 定义动画接口（蓝图实现表现层）
 * 
 * 设计要点：
 * - 继承自 ACharacter（已有移动能力、胶囊体、骨骼网格）
 * - 使用 Component 组合而非多继承（UE 推荐模式）
 * - 蓝图可继承此类做 Mesh/动画/特效配置
 */
UCLASS(abstract)
class AAFUCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AAFUCharacterBase();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

public:
	// ── Component 访问器 ──────────────────────────────

	FORCEINLINE UAFUAttributeComponent* GetAttributeComponent() const { return AttributeComponent; }
	FORCEINLINE UAFUCombatComponent* GetCombatComponent() const { return CombatComponent; }

	// ── 通用接口 ─────────────────────────────────────

	/** 受到伤害（蓝图可重写做表现） */
	UFUNCTION(BlueprintCallable, Category = "RPG|Character")
	virtual void OnReceiveDamage(float Damage, AActor* DamageCauser);

	/** 死亡处理（蓝图可重写播动画、生成特效） */
	UFUNCTION(BlueprintCallable, Category = "RPG|Character")
	virtual void OnDeath(AActor* Killer = nullptr);

	/** 是否已死亡 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Character")
	bool IsDead() const { return bIsDead; }

	UFUNCTION()
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
protected:
	// ── Components ────────────────────────────────────

	/** 属性组件 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG|Components")
	TObjectPtr<UAFUAttributeComponent> AttributeComponent;

	/** 战斗组件 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG|Components")
	TObjectPtr<UAFUCombatComponent> CombatComponent;

	// ── 状态 ──────────────────────────────────────────

	/** 是否已死亡 */
	UPROPERTY(ReplicatedUsing = OnRep_IsDead, BlueprintReadOnly, Category = "RPG|State")
	bool bIsDead = false;

	UFUNCTION()
	void OnRep_IsDead();

	// ── Replication ───────────────────────────────────

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UAFUAbilitySystemComponent* AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UAFUAttributeSet* AttributeSet;
};
