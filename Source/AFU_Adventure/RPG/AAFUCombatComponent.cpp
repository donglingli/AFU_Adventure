// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUCombatComponent.h"
#include "AAFUAttributeComponent.h"
#include "AAFUCharacterBase.h"
#include "GameFramework/Character.h"

UAFUCombatComponent::UAFUCombatComponent()
{
}

void UAFUCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("[UAFUCombatComponent] BeginPlay — Owner: %s, Range: %.0f, Cooldown: %.1fs"),
		*GetOwner()->GetName(), AttackRange, AttackCooldown);
}

// ── 战斗接口 ─────────────────────────────────────────

void UAFUCombatComponent::ExecuteAttack()
{
	if (!CanAttack())
	{
		return;
	}

	LastAttackTime = GetWorld()->GetTimeSeconds();

	UE_LOG(LogTemp, Log, TEXT("[UAFUCombatComponent] ExecuteAttack — %s"), *GetOwner()->GetName());

	// Step 4 实现：
	// 1. 做 Sweep/Overlap 检测前方敌人
	// 2. 获取攻击者 ATK（AttributeComponent->GetATK()）
	// 3. 调用目标 AttributeComponent->ApplyDamage(BaseDamage + ATK)
	// 4. Multicast 播放攻击动画/特效

	if (GetOwner()->HasAuthority())
	{
		// 服务器执行命中检测和伤害计算
		Multicast_PlayAttackFX();
	}
}

bool UAFUCombatComponent::CanAttack() const
{
	if (!GetWorld())
	{
		return false;
	}

	const float CurrentTime = GetWorld()->GetTimeSeconds();
	return (CurrentTime - LastAttackTime) >= AttackCooldown;
}

// ── RPC ──────────────────────────────────────────────

void UAFUCombatComponent::Multicast_PlayAttackFX_Implementation()
{
	// Step 4 实现：播放攻击动画 Montage、音效、粒子特效
	UE_LOG(LogTemp, Log, TEXT("[UAFUCombatComponent] Multicast_PlayAttackFX — %s"), *GetOwner()->GetName());
}
