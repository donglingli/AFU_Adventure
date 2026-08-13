// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AAFUCharacterBase.h"
#include "AAFUEnemyCharacter.generated.h"

/**
 * RPG 怪物角色 —— AI 驱动的敌对单位
 * 
 * 职责：
 * 1. AI Controller + 行为树驱动（巡逻/追击/攻击）
 * 2. 死亡后通知 GameMode（触发经验结算）
 * 3. 掉落/奖励数据
 * 
 * 设计要点：
 * - 继承 AAFUCharacterBase，复用属性和战斗
 * - 不包含 Camera（怪物不需要）
 * - 服务器权威：AI 运行在服务器，移动同步到客户端
 */
UCLASS()
class AAFUEnemyCharacter : public AAFUCharacterBase
{
	GENERATED_BODY()

public:
	AAFUEnemyCharacter();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

	//~ Begin AAFUCharacterBase Interface
	virtual void OnDeath(AActor* Killer = nullptr) override;
	//~ End AAFUCharacterBase Interface

public:
	/** 获取击杀经验奖励 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Enemy")
	int32 GetExpReward() const { return ExpReward; }

	/** 获取击杀金币奖励 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Enemy")
	int32 GetGoldReward() const { return GoldReward; }

protected:
	/** 击杀经验奖励（蓝图中配置） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Reward")
	int32 ExpReward = 10;

	/** 击杀金币奖励（蓝图中配置） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Reward")
	int32 GoldReward = 5;

	/** 怪物等级（影响属性缩放） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RPG|Stats")
	int32 EnemyLevel = 1;
};
