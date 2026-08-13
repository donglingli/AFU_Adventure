// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AAFUCharacterBase.h"
#include "AAFUPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

/**
 * RPG 玩家角色 —— 第三人称可操控角色
 * 
 * 职责：
 * 1. SpringArm + Camera（第三人称视角）
 * 2. Enhanced Input（WASD 移动 + 鼠标旋转）
 * 3. 玩家专属交互逻辑
 * 
 * 设计要点：
 * - 继承 AAFUCharacterBase，复用属性和战斗组件
 * - Camera 组件放在此类而非 Base（怪物不需要相机）
 * - 输入绑定走 PlayerController，此处处理本地移动/视角
 */
UCLASS()
class AAFUPlayerCharacter : public AAFUCharacterBase
{
	GENERATED_BODY()

public:
	AAFUPlayerCharacter();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override;
	//~ End AActor Lifecycle

	//~ Begin APawn Interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//~ End APawn Interface

public:
	// ── Component 访问器 ──────────────────────────────

	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	// ── 调试命令（控制台输入） ──────────────────────

	/** 对自己造成伤害（调试用）用法: SelfDamage 30 */
	UFUNCTION(Exec)
	void SelfDamage(float Damage);

protected:
	// ── Components ────────────────────────────────────

	/** 相机摇臂 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** 跟随相机 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPG|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	// ── 移动配置 ─────────────────────────────────────

	/** 走路速度 (cm/s) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPG|Movement")
	float WalkSpeed = 300.0f;

	/** 跑步速度 (cm/s) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPG|Movement")
	float RunSpeed = 600.0f;

	/** 是否正在跑步 */
	UPROPERTY(BlueprintReadOnly, Category = "RPG|Movement")
	bool bIsRunning = false;

	// ── Enhanced Input ────────────────────────────────

	/** 移动输入 (WASD / 左摇杆) */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> MoveAction;

	/** 视角旋转输入 (鼠标 / 右摇杆) */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> LookAction;

	/** 跳跃输入 */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> JumpAction;

	/** 冲刺/跑步切换输入 (Left Shift) */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> SprintAction;

	// ── 输入回调 ─────────────────────────────────────

	void OnMoveTriggered(const FInputActionValue& Value);
	void OnLookTriggered(const FInputActionValue& Value);
	void OnSprintStarted(const FInputActionValue& Value);
	void OnSprintCompleted(const FInputActionValue& Value);
};
