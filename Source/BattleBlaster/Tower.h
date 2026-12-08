// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tower.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATower : public ABasePawn
{
	GENERATED_BODY()

public:
	ATower();
	//用于获取玩家坦克的位置信息
	UPROPERTY(VisibleAnyWhere,Category="Custom")
	class ATank* Tank;
	//炮塔检测玩家坦克距离
	UPROPERTY(EditAnyWhere, Category = "Custom")
	float FireRange = 300.0f;
	//炮塔开火间隔
	UPROPERTY(EditAnyWhere, Category = "Custom")
	float FireRate = 2.0f;

	//是否要旋转上半身追踪玩家
	bool IsRotator = false;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void HandleDestruction();
	//检查是否开火
	void CheckFireCondition();

	bool IsInFireRang();

	void SetIsRotation();

	//是否播放炮塔旋转音频
	void PlayTurretRotatorSound();
};
