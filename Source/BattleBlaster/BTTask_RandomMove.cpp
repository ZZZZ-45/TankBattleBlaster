// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_RandomMove.h"


UBTTask_RandomMove::UBTTask_RandomMove()
{
	bNotifyTick = false;//关闭TickTask函数
	NodeName = TEXT("RandomMove");
}
EBTNodeResult::Type UBTTask_RandomMove::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	AAITankController*  OwnerAIController= Cast<AAITankController>(OwnerComp.GetAIOwner());
	APawn* Pawn= OwnerAIController->GetPawn();
	UNavigationSystemV1*  NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys)
	{
		return EBTNodeResult::Failed;
	}
	FNavLocation Result;  // 结果是 FNavLocation，不是 FVector
	const bool bFound = NavSys->GetRandomReachablePointInRadius(
		Pawn->GetActorLocation(), // Origin
		200,                     // 半径，默认2米
		Result                      // 输出
		// 可选：ANavigationData* NavData, FSharedConstNavQueryFilter QueryFilter
	);
	if (bFound)
	{
		MoveLocation = Result.Location;
		OwnerAIController->GetBlackboardComponent()->SetValueAsVector("RandomLocation", MoveLocation);
	}
	return EBTNodeResult::Succeeded;
}

