// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUAttributeComponent.h"
#include "Net/UnrealNetwork.h"

UAFUAttributeComponent::UAFUAttributeComponent()
{
	// Step 1 暂时不开启网络复制，Step 3 再激活
	// SetIsReplicatedByDefault(true);
}

void UAFUAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	// 激活网络复制（必须在 BeginPlay 之前或之中设置）
	SetIsReplicated(true);

	UE_LOG(LogTemp, Log, TEXT("[UAFUAttributeComponent] BeginPlay — Owner: %s, HP: %.0f/%.0f, ATK: %.0f, DEF: %.0f"),
		*GetOwner()->GetName(), HP, MaxHP, ATK, DEF);
}

// ── 属性修改 ─────────────────────────────────────────

float UAFUAttributeComponent::ApplyDamage(float Damage, AActor* DamageCauser)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("[UAFUAttributeComponent] ApplyDamage 只能在服务器调用！"));
		return 0.0f;
	}

	if (HP <= 0.0f || Damage <= 0.0f)
	{
		return 0.0f;
	}

	// 伤害计算：ATK - DEF，最低 1 点伤害
	const float ActualDamage = FMath::Max(Damage - DEF, 1.0f);
	const float OldHP = HP;
	HP = FMath::Max(HP - ActualDamage, 0.0f);

	UE_LOG(LogTemp, Log, TEXT("[UAFUAttributeComponent] %s 受到 %.1f 伤害 (原始: %.1f, 防御: %.1f), HP: %.0f → %.0f"),
		*GetOwner()->GetName(), ActualDamage, Damage, DEF, OldHP, HP);

	OnHealthChanged.Broadcast(DamageCauser, HP, -(OldHP - HP), MaxHP);

	// 检查死亡
	if (HP <= 0.0f)
	{
		OnDeath.Broadcast(DamageCauser);
	}

	return ActualDamage;
}

float UAFUAttributeComponent::Heal(float Amount, AActor* Healer)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return 0.0f;
	}

	if (HP <= 0.0f || Amount <= 0.0f)
	{
		return 0.0f;
	}

	const float OldHP = HP;
	HP = FMath::Min(HP + Amount, MaxHP);
	const float ActualHeal = HP - OldHP;

	UE_LOG(LogTemp, Log, TEXT("[UAFUAttributeComponent] %s 恢复了 %.1f HP (%.0f → %.0f)"),
		*GetOwner()->GetName(), ActualHeal, OldHP, HP);

	OnHealthChanged.Broadcast(Healer, HP, ActualHeal, MaxHP);

	return ActualHeal;
}

// ── RepNotify ────────────────────────────────────────

void UAFUAttributeComponent::OnRep_HP()
{
	UE_LOG(LogTemp, Log, TEXT("[UAFUAttributeComponent] OnRep_HP — %s, HP: %.0f/%.0f"),
		*GetOwner()->GetName(), HP, MaxHP);

	// 客户端收到 HP 变化 → 驱动 UI 刷新
	OnHealthChanged.Broadcast(nullptr, HP, 0.0f, MaxHP);
}

// ── Replication ──────────────────────────────────────

void UAFUAttributeComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UAFUAttributeComponent, HP);
	DOREPLIFETIME(UAFUAttributeComponent, MaxHP);
	DOREPLIFETIME(UAFUAttributeComponent, MP);
	DOREPLIFETIME(UAFUAttributeComponent, MaxMP);
	DOREPLIFETIME(UAFUAttributeComponent, ATK);
	DOREPLIFETIME(UAFUAttributeComponent, DEF);
}
