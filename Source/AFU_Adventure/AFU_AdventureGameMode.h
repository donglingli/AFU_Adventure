// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AFU_AdventureGameMode.generated.h"

/**
 * 游戏模式基类 —— 服务器独有的"裁判"
 * 
 * 职责：
 * 1. 配置默认类（Pawn、Controller、GameState 等）
 * 2. 管理玩家的登入/登出
 * 3. 控制游戏流程
 */
UCLASS(abstract)
class AAFU_AdventureGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AAFU_AdventureGameMode();

protected:

	//~ Begin AActor Lifecycle
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

	//~ Begin AGameModeBase Interface
	/** 玩家登入完成后调用（此时 PlayerController 已创建） */
	virtual void PostLogin(APlayerController* NewPlayer) override;

	/** 玩家登出时调用 */
	virtual void Logout(AController* Exiting) override;
	//~ End AGameModeBase Interface

private:
	/** 更新 GameState 中的在线玩家数 */
	void UpdatePlayerCount();
};



