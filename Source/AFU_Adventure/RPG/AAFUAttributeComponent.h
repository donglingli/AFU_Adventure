// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AAFUAttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnHealthChanged, class AActor*, Instigator, float, NewHP, float, Delta, float, MaxHP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, class AActor*, Killer);

/**
 * RPG 属性组件 —— 管理角色的 HP/MP/ATK/DEF
 * 
 * 职责：
 * 1. 存储和同步核心属性
 * 2. 提供 ApplyDamage / Heal 接口（仅服务器可修改）
 * 3. HP 归零时广播 OnDeath 委托
 * 
 * 设计要点：
 * - Component 组合模式：任何 Actor 都能挂载（玩家、怪物、可破坏物）
 * - 网络同步：服务器权威修改，客户端只读（Replicated）
 * - 委托驱动：UI/逻辑通过绑定委托响应，不依赖 Tick 轮询
 * - SetIsReplicated(true) 在 BeginPlay 中激活
 */
UCLASS(ClassGroup = (RPG), meta = (BlueprintSpawnableComponent))
class UAFUAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAFUAttributeComponent();

protected:
	//~ Begin UActorComponent Interface
	virtual void BeginPlay() override;
	//~ End UActorComponent Interface

public:
	// ── 属性修改（仅服务器调用） ──────────────────────

	/** 受到伤害（返回实际伤害值，已考虑防御） */
	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float ApplyDamage(float Damage, AActor* DamageCauser);

	/** 治疗 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float Heal(float Amount, AActor* Healer);

	// ── 属性查询 ──────────────────────────────────────

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetHP() const { return HP; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetMaxHP() const { return MaxHP; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetHPPercent() const { return MaxHP > 0.0f ? HP / MaxHP : 0.0f; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetMP() const { return MP; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetATK() const { return ATK; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	float GetDEF() const { return DEF; }

	UFUNCTION(BlueprintCallable, Category = "RPG|Attributes")
	bool IsAlive() const { return HP > 0.0f; }

protected:
	// ── Replicated 属性 ──────────────────────────────

	/** 当前生命值 */
	UPROPERTY(ReplicatedUsing = OnRep_HP, BlueprintReadOnly, Category = "RPG|Attributes")
	float HP = 100.0f;

	/** 最大生命值 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|Attributes")
	float MaxHP = 100.0f;

	/** 当前魔法值 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|Attributes")
	float MP = 50.0f;

	/** 最大魔法值 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|Attributes")
	float MaxMP = 50.0f;

	/** 攻击力 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|Attributes")
	float ATK = 10.0f;

	/** 防御力 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|Attributes")
	float DEF = 5.0f;

	// ── RepNotify ─────────────────────────────────────

	UFUNCTION()
	void OnRep_HP();

	// ── Replication ───────────────────────────────────

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// ── 委托 ──────────────────────────────────────────

	/** HP 变化时广播 */
	UPROPERTY(BlueprintAssignable, Category = "RPG|Events")
	FOnHealthChanged OnHealthChanged;

	/** 死亡时广播 */
	UPROPERTY(BlueprintAssignable, Category = "RPG|Events")
	FOnDeath OnDeath;
};
