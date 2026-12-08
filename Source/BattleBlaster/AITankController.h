// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AITank.h"
#include "Tank.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AITankController.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API AAITankController : public AAIController
{
	GENERATED_BODY()

public:
	AAITankController();
	//当前AI控制器绑定的对象
	UPROPERTY(VisibleAnywhere)
	AAITank* AITank;
	//绑定行为树
	UPROPERTY(EditAnywhere)
	UBehaviorTree* EnemyAIBehaviorTree;
	//行为树对应的黑板
	UPROPERTY(VisibleAnywhere)
	UBlackboardComponent* BlackboardComp;
	UPROPERTY(VisibleAnywhere)
	ATank* PlayerTank;

protected:
	virtual void OnPossess(APawn* InPawn) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	//调用控制tank的fire函数
	void SetPlayerTank();
	

};
