// Copyright Epic Games, Inc. All Rights Reserved.

#include "AFU_AdventureGameMode.h"
#include "AFU_AdventureGameState.h"
#include "AFU_Adventure.h"
#include "GameFramework/PlayerController.h"

AAFU_AdventureGameMode::AAFU_AdventureGameMode()
{
	// 配置默认使用我们的自定义 GameState
	GameStateClass = AAFU_AdventureGameState::StaticClass();

	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::Constructor called"), *GetClass()->GetName());
}

void AAFU_AdventureGameMode::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::PostInitializeComponents called"), *GetName());
}

void AAFU_AdventureGameMode::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::BeginPlay called"), *GetName());
}

void AAFU_AdventureGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::EndPlay called (Reason: %d)"), *GetName(), (int32)EndPlayReason);
	Super::EndPlay(EndPlayReason);
}

void AAFU_AdventureGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	// 玩家登入日志
	const FString PlayerName = NewPlayer ? NewPlayer->GetName() : TEXT("Unknown");
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameMode] PostLogin: Player '%s' has joined the game!"), *PlayerName);

	// 更新在线玩家数
	UpdatePlayerCount();
}

void AAFU_AdventureGameMode::Logout(AController* Exiting)
{
	// 玩家登出日志
	const FString PlayerName = Exiting ? Exiting->GetName() : TEXT("Unknown");
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameMode] Logout: Player '%s' is leaving the game!"), *PlayerName);

	Super::Logout(Exiting);

	// 更新在线玩家数
	UpdatePlayerCount();
}

void AAFU_AdventureGameMode::UpdatePlayerCount()
{
	// 从 GameState 获取当前玩家列表数量
	if (AAFU_AdventureGameState* GS = GetGameState<AAFU_AdventureGameState>())
	{
		const int32 NumPlayers = GS->PlayerArray.Num();
		GS->SetOnlinePlayerCount(NumPlayers);
		UE_LOG(LogAFU_Adventure, Warning, TEXT("[GameMode] Current online players: %d"), NumPlayers);
	}
}
