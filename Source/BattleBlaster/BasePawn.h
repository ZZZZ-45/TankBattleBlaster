// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/CapsuleComponent.h"
#include "Projectile.h"
#include "NiagaraFunctionLibrary.h"
#include "ItemPoolData.h"
#include "Components/AudioComponent.h"
#include "BasePawn.generated.h"


UCLASS()
class BATTLEBLASTER_API ABasePawn : public APawn
{

	GENERATED_BODY()
	

public:
	// Sets default values for this pawn's properties
	ABasePawn();
	//胶囊形状的碰撞组件
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UCapsuleComponent* CapsuleComp;

	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UStaticMeshComponent* BaseMesh;
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UStaticMeshComponent* TurretMesh;
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	USceneComponent* ProjectileSpawnPoint;
	//移动音频组件可选
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UAudioComponent* MoveAudioComp;
	//坦克底座旋转音频组件可选
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UAudioComponent* BaseRotatorAudioComp;
	//坦克炮塔旋转音频组件可选
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UAudioComponent* TurretRotatorAudioComp;

	//用于代表编辑器中的一个弹丸蓝图类！
	UPROPERTY(EditAnywhere, Category = "Custom")
	TSubclassOf<AProjectile> ProjectileClass;

	//死亡粒子效果
	UPROPERTY(EditAnywhere, Category = "Custom")
	UNiagaraSystem* DeathEffect;
	//死亡声音
	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* DeathSound;
	//开火镜头震动（可选）
	UPROPERTY(EditAnywhere, Category = "Custom")
	TSubclassOf<UCameraShakeBase>  FireCameraShakeClass;

	//死亡摄像机晃动蓝图（可选）。
	UPROPERTY(EditAnywhere, Category = "Custom")
	TSubclassOf<UCameraShakeBase> DeathCameraShakeClass;
	//随机道具池在编辑器里把 DA_ItemPool_Default 拖到这里
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UItemPoolData> ItemPool;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//坦克和炮塔上半身的旋转逻辑
	void RotateTurret(FVector LookAtTarget);

	//炮塔和坦克的发射炮弹的逻辑
	void Fire();
	//死亡销毁函数
	void HandleDestruction();
	


};
