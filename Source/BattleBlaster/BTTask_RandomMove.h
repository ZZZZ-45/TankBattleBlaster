// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "AITankController.h"
#include "NavigationSystem.h"
#include "BTTask_RandomMove.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UBTTask_RandomMove : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RandomMove();
	FVector MoveLocation;

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)  override;
	
	
	
};
