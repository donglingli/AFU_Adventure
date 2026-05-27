// Copyright Epic Games, Inc. All Rights Reserved.


#include "AFU_AdventurePlayerController.h"
#include "AFU_AdventureGameState.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "Blueprint/UserWidget.h"
#include "AFU_Adventure.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AAFU_AdventurePlayerController::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::PostInitializeComponents called"), *GetName());
}

void AAFU_AdventurePlayerController::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::BeginPlay called"), *GetName());

	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogAFU_Adventure, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AAFU_AdventurePlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Lifecycle] %s::EndPlay called (Reason: %d)"), *GetName(), (int32)EndPlayReason);
	Super::EndPlay(EndPlayReason);
}

void AAFU_AdventurePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}

		// ========== 绑定 PlayerController 级别的 Input Actions ==========
		if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Ready 按键：按下瞬间触发（Started）
			if (ReadyAction)
			{
				EnhancedInput->BindAction(ReadyAction, ETriggerEvent::Started, this, &AAFU_AdventurePlayerController::OnReadyActionTriggered);
				UE_LOG(LogAFU_Adventure, Log, TEXT("[Input] ReadyAction bound successfully."));
			}
			else
			{
				UE_LOG(LogAFU_Adventure, Warning, TEXT("[Input] ReadyAction is NOT set! Please assign IA_Ready in the Blueprint."));
			}
		}
	}
}

// ========== Input Action 回调 ==========

void AAFU_AdventurePlayerController::OnReadyActionTriggered(const FInputActionValue& Value)
{
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[Input] R key pressed → calling RequestReady()"));
	RequestReady();
}

// ========== RPC 实现 ==========

void AAFU_AdventurePlayerController::RequestReady()
{
	// 这个函数由本地玩家调用（按键、UI 按钮等）
	if (bIsReady)
	{
		UE_LOG(LogAFU_Adventure, Warning, TEXT("[PC] Already ready, ignoring duplicate request."));
		return;
	}

	UE_LOG(LogAFU_Adventure, Warning, TEXT("[PC] RequestReady called on %s"),
		HasAuthority() ? TEXT("Server") : TEXT("Client"));

	// 调用 Server RPC —— 无论在 Server 还是 Client 调用，都会在 Server 执行
	Server_RequestReady();
}

// Server RPC 验证函数 —— 防作弊检查
bool AAFU_AdventurePlayerController::Server_RequestReady_Validate()
{
	// 这里可以做防作弊验证
	// 返回 false 会断开该客户端连接！
	// 示例：如果玩家已经准备过了，拒绝重复请求
	return !bIsReady;
}

// Server RPC 实现 —— 在服务器上执行
void AAFU_AdventurePlayerController::Server_RequestReady_Implementation()
{
	// 这段代码保证只在服务器上运行
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[PC][Server] Server_RequestReady_Implementation: Player '%s' is now ready!"),
		*GetName());

	bIsReady = true;

	// 通知 GameState 增加准备人数
	if (AAFU_AdventureGameState* GS = GetWorld()->GetGameState<AAFU_AdventureGameState>())
	{
		GS->AddReadyPlayer();
	}

	// 通过 Client RPC 给这个玩家发送确认消息
	Client_ShowMessage(TEXT("You are now ready! Waiting for other players..."));
}

// Client RPC 实现 —— 在拥有该 Controller 的客户端上执行
void AAFU_AdventurePlayerController::Client_ShowMessage_Implementation(const FString& Message)
{
	// 这段代码只在特定客户端上运行
	UE_LOG(LogAFU_Adventure, Warning, TEXT("[PC][Client] Received message: %s"), *Message);

	// 在这里可以显示 UI 提示、弹出通知等
	// 例如：GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Message);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Message);
	}
}
