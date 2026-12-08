// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "AddTankMaxHealthItem.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API AAddTankMaxHealthItem : public AItemBase
{
	GENERATED_BODY()
public:
	AAddTankMaxHealthItem();
	UPROPERTY(EditAnywhere,Category="Item")
	float AddTankHealthNum = 20;

public:
	virtual void ApplyEffect_Implementation(AActor* Target) override;
	
};
