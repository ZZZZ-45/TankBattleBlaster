// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Tank.h"
#include "Tower.h"
#include "AITank.h"
#include "AITankController.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Widget.h" 
#include "BattleBlasterGameInstance.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"

void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	Tank = Cast<ATank>(Pawn);
	
	

}

void ABattleBlasterGameMode::ShowWidget()
{
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		ScreenMessageWidget = CreateWidget<UScreenMessage>(PlayerController, ScreenMessageClass);
		if (ScreenMessageWidget)
		{
			ScreenMessageWidget->AddToPlayerScreen();
			ScreenMessageWidget->SetMessageText("Get Ready!");
		}
	}

	CountdownSeconds = CountdownDelay;
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ABattleBlasterGameMode::OnCountdownTimerTimeout, 1.0f, true);
}
void ABattleBlasterGameMode::MovePlayer(float SpawnPlayer)
{
	// 4. 核心：所有东西都摆好了，移动玩家！
	Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0))->ChangePlayerFTransform(FTransform(
		FRotator(0.0f, 0.0f, 0.0f),
		FVector(600.0f - SpawnPlayer, 600.0f - SpawnPlayer, 180.0f),
		FVector(1.0f, 1.0f, 1.0f))
	);
}
void ABattleBlasterGameMode::InitEnemy()
{
	TArray<AActor*> Towers;

	TArray<AActor*> AITanks;

	int32 AITankCount = 0;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);//获得该世界下所有ATower炮塔角色
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AAITank::StaticClass(), AITanks);//获得该世界下所有AITank炮塔角色
	TowerCount = Towers.Num();
	AITankCount = AITanks.Num();
	
	if (Tank)
	{
		for (int32 i = 0;i < TowerCount;i++)
		{
			ATower* TowerActor = Cast<ATower>(Towers[i]);
			if (TowerActor)
			{
				TowerActor->Tank = Tank;
			}

		}
		for (int32 i = 0;i < AITankCount;i++)
		{
			AAITank* AITankActor = Cast<AAITank>(AITanks[i]);
			if (AITankActor)
			{
				AITankActor->Tank = Tank;
			}

		}
	}
}
//屏幕更新
void ABattleBlasterGameMode::OnCountdownTimerTimeout()
{
	if (--CountdownSeconds)
	{
		ScreenMessageWidget->SetMessageText(FString::FromInt(CountdownSeconds));
	}
	else if (CountdownSeconds <= 0)
	{
		ScreenMessageWidget->SetMessageText("Go!");
		ScreenMessageWidget->MessageTextBlock->SetVisibility(ESlateVisibility::Hidden);
		if (Tank) 
		{
			Tank->SetPlayerEnabled(true);
			GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
			InitEnemy();
		}
		
	}
}



//触发销毁函数
void ABattleBlasterGameMode::ActorDied(AActor* DeadActor)
{
	
	if (DeadActor == Tank)
	{
		Tank->Destroy();
	    IsGameOver = true;
		GameOver();
	}
	else
	{
		ATower* DeadTower = Cast<ATower>(DeadActor);
		AAITank* DeadAITank= Cast<AAITank>(DeadActor);
		if (DeadTower)
		{
			DeadTower->HandleDestruction();
		}
		if (DeadAITank)
		{
			DeadAITank->HandleDestruction();
		}
	}
	
}
//碰撞盒子胜利调用函数
void ABattleBlasterGameMode::GameOver()
{
	if (IsGameOver)
	{
		FString GameOverString = IsVictory ? "Victory" : "Defeat";
		ScreenMessageWidget->MessageTextBlock->SetVisibility(ESlateVisibility::Visible);
		ScreenMessageWidget->SetMessageText("Game " + GameOverString + " !");

		
		GetWorldTimerManager().SetTimer(MemberTimerHandle, this, &ABattleBlasterGameMode::OnGameOverTimerTimeout, GameOverDelay, false);
	}

}



//重新加载关卡
void ABattleBlasterGameMode::OnGameOverTimerTimeout()
{
	if (UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GetGameInstance()))
	{
		if (IsVictory)
		{
			BattleBlasterGameInstance->CurrentVictoryNum++;
			//_________________________________________________________________________________
			Cast<UBattleBlasterGameInstance>(UGameplayStatics::GetGameInstance(this))->SetPersistentData(
				Tank->HealthComp->CurrentHealth,Tank->HealthComp->MaxHealth,Tank->MaxProjectileNum
			);
			//__________________________________________________________________________________
			BattleBlasterGameInstance->LoadNextLevel();
		}
		else
		{
			//重头开始
			BattleBlasterGameInstance->CurrentVictoryNum = 0;
			BattleBlasterGameInstance->SelectSave = -1;
			BattleBlasterGameInstance->LoadNextLevel();
			//BattleBlasterGameInstance->RestartCurrentLevel();
		}


	}
}

//更新生命进度条
void ABattleBlasterGameMode::UpdateHUD(float CurrentHealth, float MaxHealth)
{
	if (ScreenMessageWidget)
	{
		//0.0f---1.0f
		ScreenMessageWidget->SetPlayerHealthBarPercent(CurrentHealth/ MaxHealth);


	}
}

void ABattleBlasterGameMode::UpdateProjectileHUD(float CurrentProjectileNum, float MaxProjectileNum)
{
	if (ScreenMessageWidget)
	{
		//0.0f---1.0f
		ScreenMessageWidget->SetPlayerProjectileNumberBar(CurrentProjectileNum/ MaxProjectileNum);


	}
}

