// Copyright AFU_Adventure. All Rights Reserved.

#include "AAFUGameMode.h"
#include "AAFUGameState.h"
#include "AAFUPlayerController.h"
#include "AAFUPlayerCharacter.h"
#include "AAFUEnemyCharacter.h"
#include "AAFUPlayerState.h"
#include "GameFramework/PlayerController.h"

AAFUGameMode::AAFUGameMode()
{
	// 配置默认类 —— 服务器用这些类创建对象
	DefaultPawnClass      = AAFUPlayerCharacter::StaticClass();
	PlayerControllerClass = AAFUPlayerController::StaticClass();
	GameStateClass        = AAFUGameState::StaticClass();
	PlayerStateClass      = AAFUPlayerState::StaticClass();
}

void AAFUGameMode::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] BeginPlay — RPG GameMode 初始化"));
}

void AAFUGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] EndPlay — Reason: %d"), static_cast<int32>(EndPlayReason));
}

void AAFUGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] PostLogin — Player: %s"), *NewPlayer->GetName());
	UpdatePlayerCount();
}

void AAFUGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] Logout — Controller: %s"), *Exiting->GetName());
	UpdatePlayerCount();
}

void AAFUGameMode::OnEnemyKilled(AController* Killer, AAFUEnemyCharacter* Victim)
{
	// Step 4~6 实现：给击杀者加经验，通知任务系统
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] OnEnemyKilled — Killer: %s, Victim: %s"),
		Killer ? *Killer->GetName() : TEXT("None"),
		Victim ? *Victim->GetName() : TEXT("None"));
}

void AAFUGameMode::RespawnEnemy(TSubclassOf<AAFUEnemyCharacter> EnemyClass, const FVector& SpawnLocation)
{
	// Step 5 实现：定时重生怪物
	UE_LOG(LogTemp, Log, TEXT("[AAFUGameMode] RespawnEnemy at %s"), *SpawnLocation.ToString());
}

void AAFUGameMode::UpdatePlayerCount()
{
	AAFUGameState* GS = GetGameState<AAFUGameState>();
	if (GS)
	{
		GS->SetOnlinePlayerCount(GetNumPlayers());
	}
}
