// Fill out your copyright notice in the Description page of Project Settings.


#include "AddProjectileNumItem.h"
#include "Kismet/GameplayStatics.h"

void AAddProjectileNumItem::ApplyEffect_Implementation(AActor* Target)
{
	ATank* Tank = Cast<ATank>(Target);
	if (Tank)
	{
		Tank->MaxProjectileNum++;
		Tank->CurrentProjectileNum++;
	}
	ABattleBlasterGameMode* GM = Cast<ABattleBlasterGameMode>(UGameplayStatics::GetGameMode(this));
	if (GM)
	{
		GM->UpdateProjectileHUD(Tank->CurrentProjectileNum, Tank->MaxProjectileNum);
	}
}
