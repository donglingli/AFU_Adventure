// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "AFU_AdventureGameState.generated.h"

/**
 * 游戏全局状态，复制到所有客户端
 * 用于存储所有玩家都需要看到的信息（比分、游戏时间等）
 */
UCLASS()
class AAFU_AdventureGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AAFU_AdventureGameState();

	//~ Begin AActor Interface
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	//~ End AActor Interface

	/** 获取游戏已进行的时间（秒） */
	UFUNCTION(BlueprintCallable, Category = "Game State")
	float GetGameElapsedTime() const { return GameElapsedTime; }

	/** 获取当前在线玩家数量 */
	UFUNCTION(BlueprintCallable, Category = "Game State")
	int32 GetOnlinePlayerCount() const { return OnlinePlayerCount; }

	/** 获取已准备的玩家数量 */
	UFUNCTION(BlueprintCallable, Category = "Game State")
	int32 GetReadyPlayerCount() const { return ReadyPlayerCount; }

	/** 游戏是否已开始 */
	UFUNCTION(BlueprintCallable, Category = "Game State")
	bool IsGameStarted() const { return bGameStarted; }

	/** 更新在线玩家数量（由 GameMode 调用，仅服务器） */
	void SetOnlinePlayerCount(int32 NewCount);

	/** 增加准备玩家数（由 GameMode 调用，仅服务器） */
	void AddReadyPlayer();

	/**
	 * Multicast RPC —— 服务器调用，所有客户端都会执行
	 * 当所有玩家准备好后，广播"游戏开始"
	 */
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_AnnounceGameStart();

protected:
	/** 游戏已进行的时间（秒），复制到客户端 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game State")
	float GameElapsedTime;

	/** 当前在线玩家数量，复制到客户端 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game State")
	int32 OnlinePlayerCount;

	/**
	 * 已准备的玩家数量
	 * 使用 ReplicatedUsing —— 当客户端收到新值时会自动调用 OnRep_ReadyPlayerCount
	 */
	UPROPERTY(ReplicatedUsing = OnRep_ReadyPlayerCount, BlueprintReadOnly, Category = "Game State")
	int32 ReadyPlayerCount;

	/** 游戏是否已开始 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game State")
	bool bGameStarted;

	/** RepNotify 回调 —— 客户端收到 ReadyPlayerCount 新值时调用 */
	UFUNCTION()
	void OnRep_ReadyPlayerCount();

	/** 重写：注册需要复制的属性 */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
