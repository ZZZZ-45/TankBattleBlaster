// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MapPrimaryDataAsset.generated.h"

/**
 * 
 */

UCLASS(BlueprintType)
class BATTLEBLASTER_API UMapPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	//创建地图的数组
	TArray<TArray<char>> MapArray;
	//创建地图的长度,默认长10
	UPROPERTY(EditAnywhere, Category = "MapSet")
	int32 MapLength = 10;

	int32 StartMapLength = 10;
	//是否逃出迷宫
	bool Outer = false;
	
	//地图墙壁放置比例默认0.35，最大值为1，最小为0.0f
	UPROPERTY(EditAnywhere,Category="MapSet")
	float MapWallPutPercent = 0.35f;
	//地图炮塔放置比例m默认0.05，最大值为1，最小为0.0f
	UPROPERTY(EditAnywhere, Category = "MapSet")
	float MapTowerPutPercent = 0.05f;
	//地图AITank放置比例m默认0.1，最大值为1，最小为0.0f
	UPROPERTY(EditAnywhere, Category = "MapSet")
	float MapAITankPutPercent = 0.1f;
	//玩家Tank的默认生命值,默认100，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Player")
	float TankDefaultHealth = 100.0f;
	//玩家Tank的默认伤害值,默认25.0f，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Player")
	float TankDefaultDamage = 25.0f;
	//AITank的默认生命值,默认100.0f，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float AITankDefaultHealth = 100.0f;
	//Tower的默认生命值,默认100.0f，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float TowerDefaultHealth = 100.0f;
	//AITank的默认伤害值,默认25.0f，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float AITankDefaultDamage = 25.0f;
	//Tower的默认伤害值,默认25.0f，也可在蓝图中设置
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float TowerDefaultDamage = 25.0f;
	//AITank的射程,默认400,建议搭配行为树追击MoveTo节点的距离设置，不然会很怪
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float AITankFireRange = 400.0f;
	//Tower的射程,默认400
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float TowerFireRange = 400.0f;
	//AItank开火间隔,默认2秒;
	UPROPERTY(EditAnyWhere, Category = "Enemy")
	float AITankFireRate = 2.0f;
	//炮塔开火间隔,默认2秒;
	UPROPERTY(EditAnyWhere, Category = "Enemy")
	float TowerFireRate = 2.0f;
	//每胜利一次，敌人血量增长数目,默认25.0f
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float EnemyHealthAddNum= 25.0f;
	//每胜利一次，敌人伤害增长数目,默认20.0f
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float EnemyHarmAddNum = 20.0f;
	//每胜利一次，AITank伤害增长倍率,默认1.0f
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float AITankAddMultiple = 1.0f;
	//每胜利一次，炮塔伤害增长倍率,默认2.0f
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float TowerAddMultiple = 2.0f;

public:
	//设置地图长度
	int32 SetMapLength(AActor* actor);
	//设置地图数组
	void SetMapArray();
	//设置迷宫的墙壁
	void SetMaze();
	//放置迷宫中的炮塔
	void PutTowers();
	//放置迷宫中的AITank
	void PutAITank();
	//逃出迷宫
	void OuterMaze(int16 x, int16 y);
	//获得迷宫二维数组
	TArray<TArray<char>> GetMapArray() { return MapArray; }
	//清空迷宫数组
	void ClearMapArray(){ MapArray.Empty();}
};
