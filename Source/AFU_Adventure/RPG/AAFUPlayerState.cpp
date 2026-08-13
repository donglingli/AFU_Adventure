// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUPlayerState.h"
#include "Net/UnrealNetwork.h"

AAFUPlayerState::AAFUPlayerState()
{
}

void AAFUPlayerState::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] BeginPlay — Player: %s, Level: %d, EXP: %d"),
		*GetPlayerName(), PlayerLevel, EXP);
}

// ── 数据修改 ─────────────────────────────────────────

void AAFUPlayerState::AddEXP(int32 Amount)
{
	if (!HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("[AAFUPlayerState] AddEXP 只能在服务器调用！"));
		return;
	}

	if (Amount <= 0)
	{
		return;
	}

	const int32 OldEXP = EXP;
	EXP += Amount;

	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] %s 获得 %d 经验 (%d → %d)"),
		*GetPlayerName(), Amount, OldEXP, EXP);

	// 广播经验变化
	OnEXPChanged.Broadcast(EXP, Amount);

	// 检查是否升级
	CheckLevelUp();
}

void AAFUPlayerState::AddGold(int32 Amount)
{
	if (!HasAuthority())
	{
		return;
	}

	if (Amount <= 0)
	{
		return;
	}

	Gold += Amount;
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] %s 获得 %d 金币 (总计: %d)"),
		*GetPlayerName(), Amount, Gold);
}

// ── 内部 ─────────────────────────────────────────────

void AAFUPlayerState::CheckLevelUp()
{
	if (EXP >= EXPToNextLevel)
	{
		const int32 OldLevel = PlayerLevel;
		EXP -= EXPToNextLevel;
		PlayerLevel++;

		// 下一级所需经验递增
		EXPToNextLevel = FMath::FloorToInt(EXPToNextLevel * 1.5f);

		UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] %s 升级！ Level %d → %d"),
			*GetPlayerName(), OldLevel, PlayerLevel);

		OnLevelUp.Broadcast(PlayerLevel, OldLevel);

		// 递归检查（可能一次升多级）
		CheckLevelUp();
	}
}

// ── RepNotify ────────────────────────────────────────

void AAFUPlayerState::OnRep_PlayerLevel()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] OnRep_PlayerLevel — %s, Level: %d"),
		*GetPlayerName(), PlayerLevel);
}

void AAFUPlayerState::OnRep_EXP()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] OnRep_EXP — %s, EXP: %d/%d"),
		*GetPlayerName(), EXP, EXPToNextLevel);

	// 客户端收到 EXP 变化 → 驱动 UI 刷新
	OnEXPChanged.Broadcast(EXP, 0);
}

void AAFUPlayerState::OnRep_Gold()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerState] OnRep_Gold — %s, Gold: %d"),
		*GetPlayerName(), Gold);
}

// ── Replication ──────────────────────────────────────

void AAFUPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AAFUPlayerState, PlayerLevel);
	DOREPLIFETIME(AAFUPlayerState, EXP);
	DOREPLIFETIME(AAFUPlayerState, EXPToNextLevel);
	DOREPLIFETIME(AAFUPlayerState, Gold);
}
