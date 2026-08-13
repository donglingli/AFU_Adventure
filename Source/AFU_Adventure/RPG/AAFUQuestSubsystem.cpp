// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUQuestSubsystem.h"
#include "AAFUPlayerState.h"
#include "GameFramework/PlayerController.h"

UAFUQuestSubsystem::UAFUQuestSubsystem()
{
}

void UAFUQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] Initialize — 任务子系统已启动"));
}

void UAFUQuestSubsystem::Deinitialize()
{
	Super::Deinitialize();
	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] Deinitialize — 任务子系统已关闭"));
}

// ── 任务接口 ─────────────────────────────────────────

void UAFUQuestSubsystem::AcceptQuest(APlayerController* Player, const FName& QuestID)
{
	if (!Player)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] AcceptQuest — Player: %s, Quest: %s"),
		*Player->GetName(), *QuestID.ToString());

	// Step 7 实现：
	// 1. 从 QuestTemplates 查找任务配置
	// 2. 复制到 PlayerQuests[Player]
	// 3. 同步到 PlayerState 的任务列表
}

void UAFUQuestSubsystem::UpdateProgress(APlayerController* Player, const FName& QuestID, int32 Progress)
{
	if (!Player)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] UpdateProgress — Player: %s, Quest: %s, +%d"),
		*Player->GetName(), *QuestID.ToString(), Progress);

	// Step 7 实现：
	// 1. 查找活跃任务
	// 2. CurrentProgress += Progress
	// 3. 如果 CurrentProgress >= TargetCount → CompleteQuest
	// 4. 广播 OnQuestProgressUpdated
}

TArray<FAFUQuestData> UAFUQuestSubsystem::GetActiveQuests(APlayerController* Player) const
{
	TArray<FAFUQuestData> Result;
	if (!Player)
	{
		return Result;
	}

	// Step 7 实现
	return Result;
}

bool UAFUQuestSubsystem::HasQuest(APlayerController* Player, const FName& QuestID) const
{
	if (!Player)
	{
		return false;
	}

	// Step 7 实现
	return false;
}

// ── 内部 ─────────────────────────────────────────────

void UAFUQuestSubsystem::CompleteQuest(APlayerController* Player, const FName& QuestID)
{
	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] CompleteQuest — Player: %s, Quest: %s"),
		*Player->GetName(), *QuestID.ToString());

	// Step 7 实现：
	// 1. 标记任务完成
	// 2. 发放奖励（经验/金币）
	// 3. 广播 OnQuestCompleted
	// 4. 移除任务或保留已完成状态
}

void UAFUQuestSubsystem::OnEnemyKilled(AController* Killer, AAFUEnemyCharacter* Victim)
{
	if (!Killer)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Killer);
	if (!PC)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("[UAFUQuestSubsystem] OnEnemyKilled — 检查 %s 的击杀任务"), *PC->GetName());

	// Step 7 实现：遍历该玩家的活跃任务，更新"击杀怪物"类任务的进度
}
