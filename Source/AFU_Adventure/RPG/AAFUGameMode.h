// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AAFUGameMode.generated.h"

/**
 * RPG GameMode —— 服务器独有的"裁判"
 * 
 * 职责：
 * 1. 配置默认类（Pawn、Controller、GameState、PlayerState）
 * 2. 战斗结算（击杀 → 经验分配）
 * 3. 怪物重生管理
 * 4. 游戏流程控制（开始/结束/胜利条件）
 */
UCLASS()
class AAFUGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAFUGameMode();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

	//~ Begin AGameModeBase Interface
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;
	//~ End AGameModeBase Interface

public:
	/** 怪物被击杀时调用（Server Only） */
	void OnEnemyKilled(class AController* Killer, class AAFUEnemyCharacter* Victim);

protected:
	/** 重生指定怪物 */
	void RespawnEnemy(TSubclassOf<class AAFUEnemyCharacter> EnemyClass, const FVector& SpawnLocation);

	/** 更新 GameState 中的玩家计数 */
	void UpdatePlayerCount();
};
