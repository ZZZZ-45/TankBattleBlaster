// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ItemPoolData.h"
#include "ItemFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UItemFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
    //随机道具生成器
    UFUNCTION(BlueprintCallable, Category = "Item", meta = (WorldContext = "WorldContextObject"))
    //                               世界上下文对象用于获得UWorld    
    static AItemBase* SpawnRandomItem(UObject* WorldContextObject, const UItemPoolData* Pool,
        //物品生成的位置、旋转和缩放，即变换
        const FTransform& SpawnTransform);


};
