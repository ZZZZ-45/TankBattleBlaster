// Fill out your copyright notice in the Description page of Project Settings.


#include "AITankController.h"
#include "Kismet/GameplayStatics.h"


AAITankController::AAITankController()
{
    //关键！！！开启的不只是Tick函数，还有行为树的MoveTo任务的转向
    PrimaryActorTick.bCanEverTick =true;
}

void AAITankController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    AITank = Cast<AAITank>(InPawn);
    if (EnemyAIBehaviorTree && RunBehaviorTree(EnemyAIBehaviorTree))
    {
        BlackboardComp = GetBlackboardComponent();
    }
    FTimerHandle MyTimerHandle;
    GetWorldTimerManager().SetTimer(
        MyTimerHandle,
        this,
        &AAITankController::SetPlayerTank,
        2.0f,
        true                    // true 表示循环
    );
    if (PlayerTank)
    {
        GetWorldTimerManager().ClearTimer(MyTimerHandle);
    }
}
void AAITankController::SetPlayerTank()
{
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    PlayerTank = Cast<ATank>(PlayerPawn);
}



void AAITankController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}






