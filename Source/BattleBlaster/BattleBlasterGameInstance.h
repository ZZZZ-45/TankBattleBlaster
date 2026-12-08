// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "TankPersistentData.h"
#include "BattleBlasterGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UBattleBlasterGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:

	//当前通关胜利次数,默认0；
	int32 CurrentVictoryNum = 0;

	

	//当前选中的存档,默认0
	int32 SelectSave = 0;
	//关卡最大索引
	UPROPERTY(EditAnywhere)
	int32 LastLevelIndex = 3;
	UPROPERTY(EditAnywhere)
	int32 CurrentLevelIndex = 1;
	
	//持续数据
	FTankPersistentData PersistentData;
	//是否更新持续数据
	bool IsUpdatePersistentData = false;
	//加载下一个关卡
	void LoadNextLevel();
	//重新加载当前关卡
	void RestartCurrentLevel();
	//重新开始游戏
	void RestartGame();
	//获取并设置所有存档的名字
	TArray<FString> GetAllSaveSlots();
	//改变当前胜利次数
	void ChangeVictoryNum();
	//改变PersistentData
	void SetPersistentData(float Health, float MaxHealth, float ProjectileNum);
	//获得PersistentData
	FTankPersistentData& GetPersistentData() {return PersistentData;}
	//删除存档
	void DeleteSave(int32 Index);

private:	
	//改变关卡函数
	void ChangeLevel(int32 Index);
	
	
};
