// Fill out your copyright notice in the Description page of Project Settings.

// ItemPoolData.h
#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemBase.h"
#include "ItemPoolData.generated.h"


USTRUCT(BlueprintType)
struct FItemSpawnEntry
{
    GENERATED_BODY()
    //只能在编辑器里拖入 AItemBase 或其子类
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AItemBase> ItemClass;

    // 权重越大越容易抽中                                限定不为负数
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0"))
    float Weight = 1.f;
};

UCLASS(BlueprintType)
class BATTLEBLASTER_API UItemPoolData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    //声明一个可以在编辑器里可视化配置、并在蓝图中只读的“物品生成条目数组”。
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    TArray<FItemSpawnEntry> Entries;
    //选择随机道具类，并返回它的指针。
    TSubclassOf<AItemBase> PickRandomClass() const
    {
        //总共权重和
        float Total = 0.f;
        for (const FItemSpawnEntry& E : Entries)
        {
            if (E.Weight > 0.f) Total += E.Weight;
        }
        if (Total <= 0.f) return nullptr;
        float Roll = FMath::FRandRange(0.f, Total);
        //掉落道具
        TSubclassOf<AItemBase> LastValid = nullptr;
        //加权随机算法
        for (const FItemSpawnEntry& E : Entries)
        {
            if (E.Weight <= 0.f) continue;
            LastValid = E.ItemClass;
            Roll -= E.Weight;
            if (Roll <= 0.f) return E.ItemClass;
        }
       
        return LastValid; // 防止浮点误差导致没有返回
    }

};
