// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUGameState.h"
#include "Net/UnrealNetwork.h"

AAFUGameState::AAFUGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAFUGameState::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameState] BeginPlay — RPG GameState 初始化"));
}

void AAFUGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 仅服务器更新游戏时间
	if (HasAuthority() && bGameStarted)
	{
		GameElapsedTime += DeltaSeconds;
	}
}

void AAFUGameState::SetOnlinePlayerCount(int32 NewCount)
{
	if (!HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("[AAFUGameState] SetOnlinePlayerCount 只能在服务器调用！"));
		return;
	}

	OnlinePlayerCount = NewCount;
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameState] 在线玩家数更新: %d"), OnlinePlayerCount);
}

void AAFUGameState::Multicast_AnnounceGameStart_Implementation()
{
	bGameStarted = true;
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameState] Multicast — 游戏开始！"));
}

void AAFUGameState::OnRep_OnlinePlayerCount()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameState] OnRep_OnlinePlayerCount — 客户端收到: %d"), OnlinePlayerCount);
}

void AAFUGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AAFUGameState, GameElapsedTime);
	DOREPLIFETIME(AAFUGameState, OnlinePlayerCount);
	DOREPLIFETIME(AAFUGameState, bGameStarted);
}
