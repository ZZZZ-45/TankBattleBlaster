// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "AITankController.h"
#include "Tank.h"
#include "BTServiceSetRandomMove.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UBTServiceSetRandomMove : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTServiceSetRandomMove();
	
protected:
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

public:	
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)override;

};
