// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AAFUPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEXPChanged, int32, NewEXP, int32, Delta);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLevelUp, int32, NewLevel, int32, OldLevel);

/**
 * RPG PlayerState —— 持久化的玩家数据
 * 
 * 职责：
 * 1. 存储等级 / 经验值 / 金币（Replicated）
 * 2. 升级判定逻辑（仅服务器）
 * 3. RepNotify 驱动 UI 刷新
 * 
 * 设计要点：
 * - 为什么放 PlayerState 而非 Character？
 *   → Character 可能死亡/重生/切换，PlayerState 始终存活
 *   → 断线重连时 PlayerState 能恢复数据
 * - 属性修改权限：仅服务器可修改
 * - 所有数据自动 Replicated 到所有客户端
 */
UCLASS()
class AAFUPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AAFUPlayerState();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	//~ End AActor Lifecycle

public:
	// ── 数据访问 ──────────────────────────────────────

	UFUNCTION(BlueprintCallable, Category = "RPG|PlayerState")
	int32 GetPlayerLevel() const { return PlayerLevel; }

	UFUNCTION(BlueprintCallable, Category = "RPG|PlayerState")
	int32 GetEXP() const { return EXP; }

	UFUNCTION(BlueprintCallable, Category = "RPG|PlayerState")
	int32 GetGold() const { return Gold; }

	UFUNCTION(BlueprintCallable, Category = "RPG|PlayerState")
	int32 GetEXPToNextLevel() const { return EXPToNextLevel; }

	// ── 数据修改（仅服务器） ──────────────────────────

	/** 增加经验值（服务器调用） */
	void AddEXP(int32 Amount);

	/** 增加金币（服务器调用） */
	void AddGold(int32 Amount);

protected:
	// ── Replicated 属性 ──────────────────────────────

	/** 玩家等级 */
	UPROPERTY(ReplicatedUsing = OnRep_PlayerLevel, BlueprintReadOnly, Category = "RPG|PlayerState")
	int32 PlayerLevel = 1;

	/** 当前经验值 */
	UPROPERTY(ReplicatedUsing = OnRep_EXP, BlueprintReadOnly, Category = "RPG|PlayerState")
	int32 EXP = 0;

	/** 升到下一级所需经验 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|PlayerState")
	int32 EXPToNextLevel = 100;

	/** 金币 */
	UPROPERTY(ReplicatedUsing = OnRep_Gold, BlueprintReadOnly, Category = "RPG|PlayerState")
	int32 Gold = 0;

	// ── RepNotify ─────────────────────────────────────

	UFUNCTION()
	void OnRep_PlayerLevel();

	UFUNCTION()
	void OnRep_EXP();

	UFUNCTION()
	void OnRep_Gold();

	// ── 内部 ──────────────────────────────────────────

	/** 升级判定（仅服务器） */
	void CheckLevelUp();

	// ── Replication ───────────────────────────────────

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// ── 委托（UI 绑定） ───────────────────────────────

	/** 经验值变化时广播 */
	UPROPERTY(BlueprintAssignable, Category = "RPG|Events")
	FOnEXPChanged OnEXPChanged;

	/** 升级时广播 */
	UPROPERTY(BlueprintAssignable, Category = "RPG|Events")
	FOnLevelUp OnLevelUp;
};
