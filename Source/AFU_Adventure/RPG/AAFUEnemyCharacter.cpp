// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUEnemyCharacter.h"
#include "AAFUGameMode.h"
#include "GameFramework/GameModeBase.h"

AAFUEnemyCharacter::AAFUEnemyCharacter()
{
	// 怪物不使用 Controller 旋转
	bUseControllerRotationYaw = false;
}

void AAFUEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUEnemyCharacter] BeginPlay — %s, Level: %d"),
		*GetName(), EnemyLevel);
}

void AAFUEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void AAFUEnemyCharacter::OnDeath(AActor* Killer)
{
	Super::OnDeath(Killer);

	// Step 5 实现：通知 GameMode 进行结算
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("[AAFUEnemyCharacter] %s 死亡，通知 GameMode"), *GetName());

		// 通知 GameMode：怪物被击杀
		if (AAFUGameMode* GM = GetWorld()->GetAuthGameMode<AAFUGameMode>())
		{
			GM->OnEnemyKilled(GetController(), this);
		}
	}
}
