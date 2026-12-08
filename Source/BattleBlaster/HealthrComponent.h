// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BattleBlasterGameMode.h"
#include "HealthrComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BATTLEBLASTER_API UHealthrComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthrComponent();
	//最大生命值
	UPROPERTY(EditAnywhere,Category="Custom")
	float MaxHealth=100.0f;
	//当前生命值
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	float CurrentHealth;
	//游戏模式
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	ABattleBlasterGameMode* BattleBlasterGameMode;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	//用于Player初始化生命进度条
	void SetPlayerHealthBar();
	//触发伤害委托
	UFUNCTION()
	void OnDamageTaken(AActor* DamagedActor, 
						float Damage, 
						const class UDamageType* DamageType, 
						class AController* InstigatedBy, 
						AActor* DamageCauser);

		
};
