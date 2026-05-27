// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AFU_AdventurePlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UUserWidget;
struct FInputActionValue;

/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings and network RPCs
 */
UCLASS(abstract)
class AAFU_AdventurePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	/**
	 * Server RPC —— 客户端调用，服务器执行
	 * 
	 * 关键知识点：
	 * - Server：表示这个 RPC 在服务器上执行
	 * - Reliable：保证送达（重要操作用 Reliable，频繁操作用 Unreliable）
	 * - WithValidation：需要提供验证函数，防止作弊（可选但推荐）
	 * 
	 * 客户端按下"准备"键 → 调用此函数 → 服务器执行 _Implementation
	 */
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestReady();

	/**
	 * Client RPC —— 服务器调用，只在拥有此 Controller 的客户端执行
	 * 用于服务器向特定玩家发送私人消息
	 */
	UFUNCTION(Client, Reliable)
	void Client_ShowMessage(const FString& Message);

	/** 本地调用：触发准备请求（由输入或 UI 调用） */
	UFUNCTION(BlueprintCallable, Category = "Gameplay")
	void RequestReady();

protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** Ready Input Action —— 在编辑器中设置为 IA_Ready */
	UPROPERTY(EditAnywhere, Category = "Input|Actions")
	TObjectPtr<UInputAction> ReadyAction;

	/** 当前玩家是否已准备 */
	UPROPERTY(BlueprintReadOnly, Category = "Gameplay")
	bool bIsReady = false;

	//~ Begin AActor Lifecycle
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End AActor Lifecycle

	/** Input mapping context setup + Action bindings */
	virtual void SetupInputComponent() override;

private:
	/** Ready 按键回调 */
	void OnReadyActionTriggered(const FInputActionValue& Value);

};
