// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "AddCurrentHealthItem.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API AAddCurrentHealthItem : public AItemBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Item")
	float AddTankHealthNum = 25;
	virtual void ApplyEffect_Implementation(AActor* Target) override;

};
