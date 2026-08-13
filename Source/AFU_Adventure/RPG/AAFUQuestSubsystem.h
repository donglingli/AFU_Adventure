// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AAFUQuestSubsystem.generated.h"

/**
 * 任务数据结构
 */
USTRUCT(BlueprintType)
struct FAFUQuestData
{
	GENERATED_BODY()

	/** 任务唯一 ID */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FName QuestID;

	/** 任务名称 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FText QuestName;

	/** 任务描述 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FText Description;

	/** 目标数量（如：击杀 5 只怪物） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 TargetCount = 1;

	/** 当前进度 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 CurrentProgress = 0;

	/** 任务状态 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	bool bIsCompleted = false;

	/** 任务是否已接取 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	bool bIsAccepted = false;

	/** 完成进度百分比 */
	float GetProgressPercent() const
	{
		return TargetCount > 0 ? (float)CurrentProgress / TargetCount : 0.0f;
	}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestProgressUpdated, const FAFUQuestData&, QuestData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, const FAFUQuestData&, QuestData);

/**
 * RPG 任务子系统 —— GameInstance 级别的任务管理
 * 
 * 职责：
 * 1. 管理所有玩家的任务数据（接取/进度/完成）
 * 2. 监听战斗事件，自动更新击杀类任务进度
 * 3. 完成时发放奖励 + 通知 UI
 * 
 * 设计要点：
 * - 为什么用 Subsystem 而非 Component？
 *   → 任务数据跨越关卡/角色生命周期（GameInstance 级别）
 *   → 全局唯一实例，任何代码都能方便访问
 * - DS 场景：服务器维护权威数据，通过 PlayerState 同步任务列表
 */
UCLASS()
class UAFUQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UAFUQuestSubsystem();

	//~ Begin USubsystem Interface
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~ End USubsystem Interface

	// ── 任务接口 ──────────────────────────────────────

	/** 接取任务 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Quest")
	void AcceptQuest(APlayerController* Player, const FName& QuestID);

	/** 更新任务进度 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Quest")
	void UpdateProgress(APlayerController* Player, const FName& QuestID, int32 Progress);

	/** 获取当前任务列表 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Quest")
	TArray<FAFUQuestData> GetActiveQuests(APlayerController* Player) const;

	/** 检查是否有指定任务 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Quest")
	bool HasQuest(APlayerController* Player, const FName& QuestID) const;

protected:
	/** 完成任务（内部调用，发放奖励） */
	void CompleteQuest(APlayerController* Player, const FName& QuestID);

	// ── 事件处理 ──────────────────────────────────────

	/** 监听怪物击杀事件（由 GameMode 触发） */
	void OnEnemyKilled(AController* Killer, class AAFUEnemyCharacter* Victim);

	// ── 数据 ──────────────────────────────────────────

	/** 所有任务模板（蓝图中配置） */
	TMap<FName, FAFUQuestData> QuestTemplates;

	/** 每个玩家的活跃任务：PlayerController* → QuestID → QuestData */
	TMap<TWeakObjectPtr<APlayerController>, TMap<FName, FAFUQuestData>> PlayerQuests;

public:
	// ── 委托 ──────────────────────────────────────────

	UPROPERTY(BlueprintAssignable, Category = "RPG|Quest|Events")
	FOnQuestProgressUpdated OnQuestProgressUpdated;

	UPROPERTY(BlueprintAssignable, Category = "RPG|Quest|Events")
	FOnQuestCompleted OnQuestCompleted;
};
