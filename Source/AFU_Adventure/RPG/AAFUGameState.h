// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "AAFUGameState.generated.h"

/**
 * RPG GameState —— 复制到所有客户端的全局状态
 * 
 * 职责：
 * 1. 存储世界时间、服务器状态等全局信息
 * 2. 全局事件广播（供 UI 系统监听）
 * 3. 所有 Replicated 属性自动同步到客户端
 */
UCLASS()
class AAFUGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AAFUGameState();

	//~ Begin AActor Interface
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	//~ End AActor Interface

	/** 获取游戏已进行时间 */
	UFUNCTION(BlueprintCallable, Category = "RPG|GameState")
	float GetGameElapsedTime() const { return GameElapsedTime; }

	/** 获取在线玩家数 */
	UFUNCTION(BlueprintCallable, Category = "RPG|GameState")
	int32 GetOnlinePlayerCount() const { return OnlinePlayerCount; }

	/** 更新在线玩家数（仅服务器调用） */
	void SetOnlinePlayerCount(int32 NewCount);

	/** 游戏是否已开始 */
	UFUNCTION(BlueprintCallable, Category = "RPG|GameState")
	bool IsGameStarted() const { return bGameStarted; }

	/** 广播游戏开始事件 */
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_AnnounceGameStart();

protected:
	/** 游戏进行时间 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|GameState")
	float GameElapsedTime = 0.0f;

	/** 在线玩家数 */
	UPROPERTY(ReplicatedUsing = OnRep_OnlinePlayerCount, BlueprintReadOnly, Category = "RPG|GameState")
	int32 OnlinePlayerCount = 0;

	/** 游戏是否已开始 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RPG|GameState")
	bool bGameStarted = false;

	/** 在线玩家数变化回调 */
	UFUNCTION()
	void OnRep_OnlinePlayerCount();

	//~ Begin AActor Interface
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~ End AActor Interface
};
