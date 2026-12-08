// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemFunctionLibrary.h"

AItemBase* UItemFunctionLibrary::SpawnRandomItem(UObject* WorldContextObject, const UItemPoolData* Pool, const FTransform& SpawnTransform)
{
    if (!Pool) return nullptr;
    //获得UWorld                                      “如果在获取 World（世界）的过程中失败了，请把错误信息打印到日志（Log）里，并返回一个空指针（Null）。”
    UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
    if (!World) return nullptr;
    //选择随机道具指针。
    TSubclassOf<AItemBase> ItemClass = Pool->PickRandomClass();
    if (!ItemClass) return nullptr;
    //成 Actor 时的“参数配置单
    FActorSpawnParameters Params;
    //修改配置单里的“生成碰撞处理策略”      “如果能调整位置就稍微挪一下避开碰撞；如果实在避不开，哪怕重叠了，也给我强行生成出来！”
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    return World->SpawnActor<AItemBase>(ItemClass, SpawnTransform, Params);
}
