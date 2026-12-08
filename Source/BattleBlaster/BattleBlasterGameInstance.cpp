// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameInstance.h"
#include "Kismet/GamePlayStatics.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"
#include "Blueprint/UserWidget.h"
#include "PlayerTankSaveGame.h"

void UBattleBlasterGameInstance::LoadNextLevel()
{
	if (CurrentLevelIndex < LastLevelIndex)
	{
		ChangeLevel(CurrentLevelIndex + 1);
	}
	else
	{
		RestartGame();
	}
	
}

void UBattleBlasterGameInstance::RestartCurrentLevel()
{
	ChangeLevel(CurrentLevelIndex);
}

void UBattleBlasterGameInstance::RestartGame()
{
	ChangeLevel(1);
}

//获取并设置所有存档的名字
TArray<FString> UBattleBlasterGameInstance::GetAllSaveSlots()
{
	//返回的数组
	TArray<FString> SaveNameTArray;
	//确定好了的
	FString SlotName = FString::Printf(TEXT("PlayerSlot"));
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UPlayerTankSaveGame* SaveInst = Cast<UPlayerTankSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (SaveInst && !(SaveInst->PlayerPlayGameSaveTArray.IsEmpty()))
		{
			TArray<FPlayerPlayGameSaveDataStruct>& Array = SaveInst->PlayerPlayGameSaveTArray;
			int32 Length= Array.Num();
			for (int32 i = 0;i < Length;i++)
			{
				// 1. 将 FDateTime 转换为 FString。你可以自定义格式，或者用默认格式。
				// %Y-%m-%d %H:%M:%S 会输出类似 "2026-11-02 14:30:00"
				FString TimeString = Array[i].RecordTime.ToString(TEXT("%Y-%m-%d %H:%M:%S"));
				// 2. 用 Printf 将整数和字符串拼接
				// %d 对应整数，%s 对应字符串（注意字符串前面必须加 * 解引用）
				FString Result = FString::Printf(TEXT("等级: %d | 时间: %s"), Array[i].RecordVictoryNum, *TimeString);
				SaveNameTArray.Add(Result);
			}

			// 输出结果："等级: 10 | 时间: 2026-11-02 14:30:00"
		}
	}
	return SaveNameTArray;

}

void UBattleBlasterGameInstance::ChangeVictoryNum()
{
	
	FString SlotName = FString::Printf(TEXT("PlayerSlot"));
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UPlayerTankSaveGame* SaveInst = Cast<UPlayerTankSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (SaveInst && !(SaveInst->PlayerPlayGameSaveTArray.IsEmpty()))
		{
			TArray<FPlayerPlayGameSaveDataStruct>& Array = SaveInst->PlayerPlayGameSaveTArray;
			if (SelectSave == -1)
			{
				CurrentVictoryNum = 0;
				
			}
			else
			{
				CurrentVictoryNum = Array[SelectSave].RecordVictoryNum;
				
			}
		}
	}

}

void UBattleBlasterGameInstance::SetPersistentData(float Health, float MaxHealth, float ProjectileNum)
{
	PersistentData.Health = Health;
	PersistentData.MaxHealth = MaxHealth;
	PersistentData.ProjectileNum = ProjectileNum;
	IsUpdatePersistentData = true;

}

void UBattleBlasterGameInstance::DeleteSave(int32 Index)
{
	FString SlotName = FString::Printf(TEXT("PlayerSlot"));
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UPlayerTankSaveGame* SaveInst = Cast<UPlayerTankSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (SaveInst && !(SaveInst->PlayerPlayGameSaveTArray.IsEmpty()))
		{
			TArray<FPlayerPlayGameSaveDataStruct>& Array = SaveInst->PlayerPlayGameSaveTArray;
			if (Array.IsValidIndex(Index))
			{
				Array.RemoveAt(Index);
				// 删完一定要存档！
				UGameplayStatics::SaveGameToSlot(SaveInst, SlotName, 0);
			}
			
		}
	}
	
}


void UBattleBlasterGameInstance::ChangeLevel(int32 Index)
{
	if (Index > 0 && Index <= LastLevelIndex)
	{
		CurrentLevelIndex = Index;
		//拼接关卡名
		FString LevelNameString=FString::Printf(TEXT("Level_%d"), CurrentLevelIndex);
		UGameplayStatics::OpenLevel(GetWorld(), *LevelNameString);
	}
	
}