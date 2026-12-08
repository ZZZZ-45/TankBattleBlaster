// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PlayerTankSaveGame.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)             // BlueprintType：可以在蓝图中作为变量类型
struct FPlayerPlayGameSaveDataStruct                   // 命名约定：以 F 开头
{
	GENERATED_BODY()   // 必须是第一行
public:
	//存档记录的胜利数
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RecordVictoryNum = 0;
	//存档玩家最大生命值
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecordPlayerMaxHealth;
	//存档玩家当前生命值
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecordPlayerCurrentHealth;
	//存档玩家当前弹丸数量值
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecordMaxProjectileNum;
	//存档时间
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FDateTime RecordTime;
	FPlayerPlayGameSaveDataStruct() {}
	FPlayerPlayGameSaveDataStruct(int32 InRecordVictoryNum,
		float InRecordPlayerMaxHealth,
		float InRecordPlayerCurrentHealth,
		float InRecordMaxProjectileNum,
		FDateTime InRecordTime) :
		RecordVictoryNum(InRecordVictoryNum), RecordPlayerMaxHealth(InRecordPlayerMaxHealth),
		RecordPlayerCurrentHealth(InRecordPlayerCurrentHealth), RecordMaxProjectileNum(InRecordMaxProjectileNum), RecordTime(InRecordTime) {
	}

};

UCLASS()
class BATTLEBLASTER_API UPlayerTankSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	//玩家存档数组,可编写是为了方便测试
	UPROPERTY(EditAnywhere, Category = "MapSet")
	TArray<FPlayerPlayGameSaveDataStruct> PlayerPlayGameSaveTArray;
	
};
