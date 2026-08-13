// Copyright AFU_Adventure. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AAFUPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UUserWidget;
struct FInputActionValue;

/**
 * RPG PlayerController —— 玩家输入与 UI 的"大脑"
 * 
 * 职责：
 * 1. Enhanced Input 配置（移动/攻击/交互）
 * 2. HUD Widget 创建与管理
 * 3. Camera 模式管理
 * 4. 客户端 → 服务器的 RPC 入口
 */
UCLASS()
class AAFUPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAFUPlayerController();

protected:
	//~ Begin AActor Lifecycle
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

	//~ Begin APlayerController Interface
	virtual void SetupInputComponent() override;
	//~ End APlayerController Interface

	// ── RPC ──────────────────────────────────────────

	/** 客户端请求攻击（Server RPC） */
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestAttack();

	/** 客户端请求与 NPC 交互（Server RPC） */
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestInteract(class AActor* Target);

	/** 服务器向客户端发送消息（Client RPC） */
	UFUNCTION(Client, Reliable)
	void Client_ShowMessage(const FString& Message);

	// ── 输入回调 ─────────────────────────────────────

	/** 本地触发攻击请求 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Input")
	void RequestAttack();

	/** 本地触发交互请求 */
	UFUNCTION(BlueprintCallable, Category = "RPG|Input")
	void RequestInteract();

	// ── UI ───────────────────────────────────────────

	/** 创建并显示 HUD */
	UFUNCTION(BlueprintCallable, Category = "RPG|UI")
	void CreateHUD();

protected:
	// ── Enhanced Input ────────────────────────────────

	/** 默认 Input Mapping Context */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TArray<TObjectPtr<UInputMappingContext>> DefaultMappingContexts;

	/** 攻击输入动作 */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> AttackAction;

	/** 交互输入动作 */
	UPROPERTY(EditAnywhere, Category = "RPG|Input")
	TObjectPtr<UInputAction> InteractAction;

	// ── UI ───────────────────────────────────────────

	/** HUD Widget 类（蓝图中设置） */
	UPROPERTY(EditAnywhere, Category = "RPG|UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	/** HUD Widget 实例 */
	UPROPERTY(BlueprintReadOnly, Category = "RPG|UI")
	TObjectPtr<UUserWidget> HUDWidget;

	// ── 输入回调 ─────────────────────────────────────

	void OnAttackTriggered(const FInputActionValue& Value);
	void OnInteractTriggered(const FInputActionValue& Value);
};
