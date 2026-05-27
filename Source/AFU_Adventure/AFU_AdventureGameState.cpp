// Copyright Epic Games, Inc. All Rights Reserved.

#include "AFU_AdventureGameState.h"
#include "AFU_Adventure.h"
#include "Net/UnrealNetwork.h"

AAFU_AdventureGameState::AAFU_AdventureGameState()
	: GameElapsedTime(0.f)
	, OnlinePlayerCount(0)
	, ReadyPlayerCount(0)
	, bGameStarted(false)
{
	// 开启 Tick，用于累加游戏时间
	PrimaryActorTick.bCanEverTick = true;

	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] %s::Constructor called"), *GetClass()->GetName());
}

void AAFU_AdventureGameState::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] %s::BeginPlay called"), *GetName());
}

void AAFU_AdventureGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 只在服务器累加时间（然后通过属性复制同步给客户端）
	if (HasAuthority())
	{
		GameElapsedTime += DeltaSeconds;
	}
}

void AAFU_AdventureGameState::SetOnlinePlayerCount(int32 NewCount)
{
	// 只有服务器才能修改（GameMode 调用）
	if (HasAuthority())
	{
		OnlinePlayerCount = NewCount;
		UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] OnlinePlayerCount updated to: %d"), OnlinePlayerCount);
	}
}

void AAFU_AdventureGameState::AddReadyPlayer()
{
	// 只有服务器才能修改
	if (HasAuthority())
	{
		ReadyPlayerCount++;
		UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] ReadyPlayerCount updated to: %d/%d"),
			ReadyPlayerCount, OnlinePlayerCount);

		// 检查是否所有人都准备好了
		if (ReadyPlayerCount >= OnlinePlayerCount && OnlinePlayerCount > 0)
		{
			bGameStarted = true;
			UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] All players ready! Starting game..."));

			// 通过 Multicast RPC 广播游戏开始
			Multicast_AnnounceGameStart();
		}
	}
}

void AAFU_AdventureGameState::Multicast_AnnounceGameStart_Implementation()
{
	// 这个函数在所有端（Server + 所有 Client）都会执行
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState] === GAME START! === (executed on %s)"),
		HasAuthority() ? TEXT("Server") : TEXT("Client"));

	// 在这里可以触发 UI 提示、播放音效、开始倒计时等
	// 例如：触发一个蓝图事件给 UI 层
}

void AAFU_AdventureGameState::OnRep_ReadyPlayerCount()
{
	// 这个回调只在 Client 端执行（当 Server 修改了 ReadyPlayerCount 并同步到 Client 时触发）
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameState][Client] OnRep_ReadyPlayerCount: %d players ready!"),
		ReadyPlayerCount);

	// 在这里可以更新客户端 UI，比如显示 "2/4 玩家已准备"
}

void AAFU_AdventureGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 注册需要网络复制的属性
	DOREPLIFETIME(AAFU_AdventureGameState, GameElapsedTime);
	DOREPLIFETIME(AAFU_AdventureGameState, OnlinePlayerCount);
	DOREPLIFETIME(AAFU_AdventureGameState, ReadyPlayerCount);
	DOREPLIFETIME(AAFU_AdventureGameState, bGameStarted);
}
