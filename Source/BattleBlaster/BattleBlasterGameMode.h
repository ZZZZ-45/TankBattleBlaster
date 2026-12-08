// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ScreenMessage.h"
#include "BattleBlasterGameMode.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ABattleBlasterGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	FTimerHandle MemberTimerHandle;

	void InitEnemy();

	void ShowWidget();


	void MovePlayer(float SpawnPlayer);

	//编辑器中拿取控件蓝图
	UPROPERTY(EditAnywhere)
	TSubclassOf<UScreenMessage> ScreenMessageClass;

	//
	UPROPERTY(VisibleAnywhere)
	UScreenMessage* ScreenMessageWidget;
	//玩家坦克
	class ATank* Tank;
	int32 TowerCount;//剩余炮台数
	//计时器
	UPROPERTY(EditAnywhere)
	float GameOverDelay = 3.0f;
	//获胜
	bool IsVictory = false;
	//游戏结束
	bool IsGameOver = false;
	//游戏开始倒计时-1（有1秒延迟）
	UPROPERTY(EditAnywhere, Category = "Input")
	int32 CountdownDelay = 3;

	int32 CountdownSeconds;

	FTimerHandle CountdownTimerHandle;

	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	

	

public:
	void ActorDied(AActor* DeadActor);
	//计时函数
	void OnGameOverTimerTimeout();
	//屏幕更新
	void OnCountdownTimerTimeout();
	//碰撞盒子胜利调用函数
	void GameOver();
	//更新生命进度条
	void UpdateHUD(float CurrentHealth,float MaxHealth);
	//更新玩家弹丸数量进度条
	void UpdateProjectileHUD(float CurrentProjectileNum, float MaxProjectileNum);
	


};
