// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Projectile.generated.h"

UCLASS()
class BATTLEBLASTER_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectile();
	//静态网格体弹丸组件
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UStaticMeshComponent* ProjectileMesh;
	//弹丸移动组件
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UProjectileMovementComponent* ProjectileMovementComp;
	//弹道拖尾粒子
	UPROPERTY(EditAnywhere, Category = "Custom")
	UNiagaraComponent* TrailParticles;
	//击中粒子
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UNiagaraSystem* HitParticles;
	//弹丸发射声音
	UPROPERTY(EditAnywhere, Category = "Custom")
	USoundBase* LaunchSound;
	//弹丸击中声音
	UPROPERTY(EditAnywhere, Category = "Custom")
	USoundBase* HitSound;
	//弹丸伤害
	UPROPERTY(EditAnywhere, Category = "Custom")
	float Damage = 25.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent ,
				AActor* OtherActor,
			   UPrimitiveComponent* OtherComp, 
				FVector NormalImpulse, 
			   const FHitResult& Hit);

};
