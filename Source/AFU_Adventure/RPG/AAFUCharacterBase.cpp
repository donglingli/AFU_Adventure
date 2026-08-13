// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUCharacterBase.h"
#include "AAFUAttributeComponent.h"
#include "AAFUCombatComponent.h"
#include "UAFUAbilitySystemComponent.h"
#include "UAFUAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"

AAFUCharacterBase::AAFUCharacterBase()
{
	// 创建 Component 子对象
	AttributeComponent = CreateDefaultSubobject<UAFUAttributeComponent>(TEXT("AttributeComponent"));
	CombatComponent    = CreateDefaultSubobject<UAFUCombatComponent>(TEXT("CombatComponent"));
	AbilitySystemComponent = CreateDefaultSubobject<UAFUAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AttributeSet = CreateDefaultSubobject<UAFUAttributeSet>(TEXT("AttributeSet"));

	// 加载默认骨骼网格（UE5 Manny，需项目包含第三人称模板内容）
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> DefaultMesh(
		TEXT("/Script/Engine.SkeletalMesh'/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple'"));
	if (DefaultMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMeshAsset(DefaultMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	}
}

void AAFUCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("[AAFUCharacterBase] BeginPlay — %s, Role: %s"),
		*GetName(),
		HasAuthority() ? TEXT("Authority") : TEXT("SimulatedProxy"));

	// 绑定委托：属性组件 HP 归零 → 角色死亡
	// if (AttributeComponent)
	// {
	// 	AttributeComponent->OnDeath.AddDynamic(this, &AAFUCharacterBase::OnDeath);
	// }
}

void AAFUCharacterBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	UE_LOG(LogTemp, Log, TEXT("[AAFUCharacterBase] EndPlay — %s, Reason: %d"), *GetName(), (int32)EndPlayReason);
}

void AAFUCharacterBase::OnReceiveDamage(float Damage, AActor* DamageCauser)
{
	if (bIsDead || !AttributeComponent)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("[AAFUCharacterBase] %s 受到 %.1f 伤害，来源: %s"),
		*GetName(), Damage, DamageCauser ? *DamageCauser->GetName() : TEXT("Unknown"));

	AttributeComponent->ApplyDamage(Damage, DamageCauser);
}

void AAFUCharacterBase::OnDeath(AActor* Killer)
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;
	UE_LOG(LogTemp, Log, TEXT("[AAFUCharacterBase] %s 死亡！击杀者: %s"), *GetName(),
		Killer ? *Killer->GetName() : TEXT("Unknown"));

	// Step 4~5 实现：
	// - 禁用碰撞
	// - 播放死亡动画（蓝图事件）
	// - 通知 GameMode
}

UAbilitySystemComponent* AAFUCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AAFUCharacterBase::OnRep_IsDead()
{
	UE_LOG(LogTemp, Log, TEXT("[AAFUCharacterBase] OnRep_IsDead — %s, bIsDead: %s"),
		*GetName(), bIsDead ? TEXT("true") : TEXT("false"));

	// 客户端收到死亡状态变化 → 触发死亡表现
	if (bIsDead)
	{
		// Step 4：播放死亡动画/特效（蓝图事件）
	}
}

void AAFUCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AAFUCharacterBase, bIsDead);
}
