// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "Tank.h"
#include "AddProjectileNumItem.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API AAddProjectileNumItem : public AItemBase
{
	GENERATED_BODY()

public:
	virtual void ApplyEffect_Implementation(AActor* Target) override;

};
