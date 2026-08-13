// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUPlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"

AAFUPlayerCharacter::AAFUPlayerCharacter()
{
	// 第三人称标准配置：不随控制器旋转 Pawn，只旋转相机
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw   = false;
	bUseControllerRotationRoll  = false;

	// 角色移动组件配置
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->bOrientRotationToMovement = true;
		MoveComp->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
		MoveComp->MaxWalkSpeed = WalkSpeed;
		MoveComp->BrakingDecelerationWalking = 2000.0f;
		MoveComp->bCanWalkOffLedges = true;
		MoveComp->bCanWalkOffLedgesWhenCrouching = true;
		MoveComp->JumpZVelocity = 600.0f;
		MoveComp->AirControl = 0.35f;
		MoveComp->MaxAcceleration = 1500.0f;
	}

	// 创建相机摇臂
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true; // 摇臂跟随 Controller 旋转
	CameraBoom->bEnableCameraLag = true;         // 相机平滑跟随
	CameraBoom->CameraLagSpeed = 3.0f;
	CameraBoom->bEnableCameraRotationLag = true;
	CameraBoom->CameraRotationLagSpeed = 10.0f;

	// 创建跟随相机
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false; // 相机本身不旋转，由摇臂驱动
}

void AAFUPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerCharacter] BeginPlay — %s, IsLocallyControlled: %s"),
		*GetName(), IsLocallyControlled() ? TEXT("true") : TEXT("false"));
}

void AAFUPlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void AAFUPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AAFUPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 仅在本地控制端绑定输入
	if (!IsLocallyControlled())
	{
		return;
	}

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAFUPlayerCharacter::OnMoveTriggered);
		}
		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAFUPlayerCharacter::OnLookTriggered);
		}
		if (JumpAction)
		{
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (SprintAction)
		{
			EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &AAFUPlayerCharacter::OnSprintStarted);
			EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &AAFUPlayerCharacter::OnSprintCompleted);
		}
	}
}

// ── 输入回调 ─────────────────────────────────────────

void AAFUPlayerCharacter::OnMoveTriggered(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller)
	{
		// 前向 = Controller 的 Yaw 方向
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDir   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDir, MovementVector.Y);
		AddMovementInput(RightDir, MovementVector.X);
	}
}

void AAFUPlayerCharacter::OnLookTriggered(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AAFUPlayerCharacter::OnSprintStarted(const FInputActionValue& Value)
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = RunSpeed;
		bIsRunning = true;
	}
}

void AAFUPlayerCharacter::OnSprintCompleted(const FInputActionValue& Value)
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = WalkSpeed;
		bIsRunning = false;
	}
}

// ── 调试命令 ─────────────────────────────────────────

void AAFUPlayerCharacter::SelfDamage(float Damage)
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUPlayerCharacter] 调试: SelfDamage %.1f"), Damage);
	OnReceiveDamage(Damage, this);
}
