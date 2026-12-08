// Fill out your copyright notice in the Description page of Project Settings.


#include "AddCurrentHealthItem.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"

void AAddCurrentHealthItem::ApplyEffect_Implementation(AActor* Target)
{
	ATank* Tank = Cast<ATank>(Target);
	if (Tank)
	{
		if ((Tank->HealthComp->MaxHealth - AddTankHealthNum) >= Tank->HealthComp->CurrentHealth)
		{
			Tank->HealthComp->CurrentHealth = Tank->HealthComp->CurrentHealth + AddTankHealthNum;
		}
		else
		{
			Tank->HealthComp->CurrentHealth = Tank->HealthComp->MaxHealth;
		}
	}
	ABattleBlasterGameMode* GM = Cast<ABattleBlasterGameMode>(UGameplayStatics::GetGameMode(this));
	if (GM)GM->UpdateHUD(Tank->HealthComp->CurrentHealth, Tank->HealthComp->MaxHealth);

}
