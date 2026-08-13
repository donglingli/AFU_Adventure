// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AAFUCombatComponent.generated.h"

/**
 * RPG 战斗组件 —— 处理攻击、伤害计算、命中检测
 * 
 * 职责：
 * 1. 执行攻击逻辑（近战/远程）
 * 2. 伤害计算与命中检测
 * 3. 服务器权威：客户端请求 → 服务器执行 → Multicast 表现
 * 
 * 设计要点：
 * - 挂载在 Character 上，攻击逻辑与角色分离
 * - RPC 走 Owner Actor 的通道（Component 不单独建立连接）
 * - 攻击冷却、连击系统可在此扩展
 */
UCLASS(ClassGroup = (RPG), meta = (BlueprintSpawnableComponent))
class UAFUCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAFUCombatComponent();

protected:
	//~ Begin UActorComponent Interface
	virtual void BeginPlay() override;
	//~ End UActorComponent Interface

public:
	// ── 战斗接口 ──────────────────────────────────────

	/** 执行攻击（仅在服务器执行实际逻辑） */
	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	void ExecuteAttack();

	/** 检查是否在攻击冷却中 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	bool CanAttack() const;

	/** 获取攻击范围 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	float GetAttackRange() const { return AttackRange; }

protected:
	// ── 配置 ──────────────────────────────────────────

	/** 近战攻击范围 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Combat|Config")
	float AttackRange = 150.0f;

	/** 攻击冷却时间（秒） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Combat|Config")
	float AttackCooldown = 0.5f;

	/** 基础伤害（会被 AttributeComponent 的 ATK 加成） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Combat|Config")
	float BaseDamage = 10.0f;

	// ── 状态 ──────────────────────────────────────────

	/** 上次攻击时间（用于冷却判定） */
	float LastAttackTime = 0.0f;

	// ── RPC ───────────────────────────────────────────

	/** Multicast：播放攻击表现（动画/特效/音效） */
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayAttackFX();
};
