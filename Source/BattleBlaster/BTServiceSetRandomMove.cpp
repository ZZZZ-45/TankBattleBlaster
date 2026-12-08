// Fill out your copyright notice in the Description page of Project Settings.


#include "BTServiceSetRandomMove.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

UBTServiceSetRandomMove::UBTServiceSetRandomMove()
{
	bNotifyBecomeRelevant = false;
	bNotifyTick =true;   // 默认已经是 true
	NodeName=TEXT("SetIsBeginRandomMove");
	
}

void UBTServiceSetRandomMove::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
}
void UBTServiceSetRandomMove::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	//初始化。
	AAITankController* OwnerAIController = Cast<AAITankController>(OwnerComp.GetAIOwner());
	UBlackboardComponent* Blackboard = OwnerAIController->GetBlackboardComponent();
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	ATank* PlayerTank = Cast<ATank>(PlayerPawn);

	if (OwnerAIController && Blackboard && PlayerTank)
	{
		if (OwnerAIController->LineOfSightTo(PlayerTank))
		{
			Blackboard->SetValueAsBool("IsBeginRandomMove", false);
			FVector CurrentTargetLoc = Blackboard->GetValueAsVector("PlayerLocation");
			FVector NewTargetLoc = PlayerTank->GetActorLocation();
			// 2. 使用容差比较（Tolerance），而不是绝对相等 ==
			// 如果玩家移动距离超过 150 单位，才更新黑板
			// 这样能极大减少 MoveTo 的重置频率！
			if (FVector::DistSquared(CurrentTargetLoc, NewTargetLoc) > FMath::Square(100.0f))
			{
				Blackboard->SetValueAsVector("PlayerLocation", NewTargetLoc);
			}
		}
		else
		{
			Blackboard->SetValueAsBool("IsBeginRandomMove", true);
		}
	}
	
}

