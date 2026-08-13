// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

AAFUPlayerController::AAFUPlayerController()
{
}

void AAFUPlayerController::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] BeginPlay — 本地角色: %s"),
		IsLocalController() ? TEXT("Local") : TEXT("Remote"));

	// 添加 Enhanced Input Mapping Context
	if (IsLocalController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (const TObjectPtr<UInputMappingContext>& MappingContext : DefaultMappingContexts)
			{
				if (MappingContext)
				{
					Subsystem->AddMappingContext(MappingContext, 0);
				}
			}
		}
	}

	// 创建 HUD
	CreateHUD();
}

void AAFUPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] EndPlay — Reason: %d"), (int32)EndPlayReason);
}

void AAFUPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// 仅在本地控制的客户端绑定输入
	if (!IsLocalController())
	{
		return;
	}

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (AttackAction)
		{
			EnhancedInput->BindAction(AttackAction, ETriggerEvent::Triggered, this, &AAFUPlayerController::OnAttackTriggered);
		}
		if (InteractAction)
		{
			EnhancedInput->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AAFUPlayerController::OnInteractTriggered);
		}
	}
}

// ── RPC 实现 ────────────────────────────────────────

void AAFUPlayerController::Server_RequestAttack_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] Server_RequestAttack — 来自 %s"), *GetName());
	// Step 4 实现：调用 CombatComponent 执行攻击
}

bool AAFUPlayerController::Server_RequestAttack_Validate()
{
	return true; // Step 4 加强校验
}

void AAFUPlayerController::Server_RequestInteract_Implementation(AActor* Target)
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] Server_RequestInteract — Target: %s"),
		Target ? *Target->GetName() : TEXT("None"));
	// Step 7 实现：触发 NPC 交互 / 任务对话
}

bool AAFUPlayerController::Server_RequestInteract_Validate(AActor* Target)
{
	return Target != nullptr; // 基本校验：目标必须有效
}

void AAFUPlayerController::Client_ShowMessage_Implementation(const FString& Message)
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] Client_ShowMessage: %s"), *Message);
	// Step 8 实现：显示到 HUD
}

// ── 输入回调 ─────────────────────────────────────────

void AAFUPlayerController::RequestAttack()
{
	if (HasAuthority())
	{
		Server_RequestAttack_Implementation();
	}
	else
	{
		Server_RequestAttack();
	}
}

void AAFUPlayerController::RequestInteract()
{
	// Step 7 实现：射线检测获取交互目标，然后调用 Server RPC
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] RequestInteract"));
}

void AAFUPlayerController::OnAttackTriggered(const FInputActionValue& Value)
{
	RequestAttack();
}

void AAFUPlayerController::OnInteractTriggered(const FInputActionValue& Value)
{
	RequestInteract();
}

// ── UI ───────────────────────────────────────────────

void AAFUPlayerController::CreateHUD()
{
	if (!IsLocalController() || !HUDWidgetClass)
	{
		return;
	}

	HUDWidget = CreateWidget<UUserWidget>(this, HUDWidgetClass);
	if (HUDWidget)
	{
		HUDWidget->AddToViewport();
		UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerController] HUD 已创建"));
	}
}
