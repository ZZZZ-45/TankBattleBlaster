// Fill out your copyright notice in the Description page of Project Settings.


#include "AddTankMaxHealthItem.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"

AAddTankMaxHealthItem::AAddTankMaxHealthItem()
{
}

void AAddTankMaxHealthItem::ApplyEffect_Implementation(AActor* Target)
{
	ATank* Tank = Cast<ATank>(Target);
	if (Tank)
	{
		Tank->HealthComp->MaxHealth = Tank->HealthComp->MaxHealth+ AddTankHealthNum;
		Tank->HealthComp->CurrentHealth = Tank->HealthComp->CurrentHealth + AddTankHealthNum;
		ABattleBlasterGameMode* GM = Cast<ABattleBlasterGameMode>(UGameplayStatics::GetGameMode(this));
		if(GM)GM->UpdateHUD(Tank->HealthComp->CurrentHealth, Tank->HealthComp->MaxHealth);
		

	}
}
