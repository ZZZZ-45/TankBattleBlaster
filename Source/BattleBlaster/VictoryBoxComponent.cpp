// Fill out your copyright notice in the Description page of Project Settings.


#include "VictoryBoxComponent.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "BattleBlasterGameMode.h"

UVictoryBoxComponent::UVictoryBoxComponent()
{
    
}

void UVictoryBoxComponent::BeginPlay()
{    
    Super::BeginPlay();
    OnComponentBeginOverlap.AddDynamic(this, &UVictoryBoxComponent::HandleVictoryOverlap);
}

void UVictoryBoxComponent::HandleVictoryOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    ATank* PlayerTank = Cast<ATank>(OtherActor);
    if (PlayerTank)
    {
        ABattleBlasterGameMode* BattleBlasterGameMode = Cast<ABattleBlasterGameMode>(UGameplayStatics::GetGameMode(this));
        if (BattleBlasterGameMode)
        {
    
            BattleBlasterGameMode->IsGameOver = true;
            BattleBlasterGameMode->IsVictory = true;
            BattleBlasterGameMode->GameOver();

        }
    }
}
