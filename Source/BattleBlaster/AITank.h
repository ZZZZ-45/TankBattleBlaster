// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tank.h"
#include "HealthrComponent.h"
#include "AITank.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API AAITank : public ABasePawn
{
	GENERATED_BODY()

public:
	AAITank();
	//用于获取玩家坦克的位置信息
	UPROPERTY(VisibleAnyWhere, Category = "Custom")
	class ATank* Tank;
	//弹丸射程
	UPROPERTY(EditAnywhere)
	float FireRange;
	//AITank开火间隔
	UPROPERTY(EditAnyWhere, Category = "Custom")
	float FireRate = 2.0f;
	//是否旋转炮塔
	bool IsRotator = false;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	//是否在开火范围内
	bool IsInFireRang();
	//执行销毁
	void HandleDestruction();
	//
	void SetIsRotation();
	//
	void CheckFireCondition();
};
