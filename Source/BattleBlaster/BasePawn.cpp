// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "BasePawn.h"
#include "Projectile.h"
#include "Kismet/GameplayStatics.h"
#include "ItemFunctionLibrary.h"

// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	//挂载组件
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));

	SetRootComponent(CapsuleComp);

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));

	BaseMesh->SetupAttachment(CapsuleComp);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));

	TurretMesh->SetupAttachment(BaseMesh);

	ProjectileSpawnPoint= CreateDefaultSubobject<USceneComponent>(TEXT(" ProjectileSpawnPoint"));

	ProjectileSpawnPoint->SetupAttachment(TurretMesh);

	MoveAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("MoveAudioComp"));

	MoveAudioComp->SetupAttachment(CapsuleComp);

	BaseRotatorAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("BaseRotatorAudioComp"));

	BaseRotatorAudioComp->SetupAttachment(CapsuleComp);

	TurretRotatorAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("TurretRotatorAudioComp"));

	TurretRotatorAudioComp->SetupAttachment(CapsuleComp);

}

// Called when the game starts or when spawned（并未使用）
void ABasePawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame（并未使用）
void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input并未使用。
void ABasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

//炮塔和坦克的上半部旋转函数
void ABasePawn::RotateTurret(FVector LookAtTarget)
{
	//获得需要旋转值
	 FRotator LookAtRotation = FRotator(0.0f, (LookAtTarget - TurretMesh->GetComponentLocation()).Rotation().Yaw, 0.0f);

	 //平衡旋转函数使其平滑
	 TurretMesh->SetWorldRotation(FMath::RInterpTo(TurretMesh->GetComponentRotation(),
									LookAtRotation,
									GetWorld()->GetDeltaSeconds(),
									10.0f
									)
	 );
}
//开火函数
void ABasePawn::Fire()
{
	//获得当前对象的位置和旋转
	FVector SpawnLocaltion=ProjectileSpawnPoint->GetComponentLocation();
	FRotator SpawnRotation=ProjectileSpawnPoint->GetComponentRotation();
	//开启开火镜头晃动
	if (FireCameraShakeClass)
	{
		if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			PlayerController->ClientStartCameraShake(FireCameraShakeClass);

		}
	}

	//开火时生成一个弹丸
	AProjectile* Projectile=GetWorld()->SpawnActor<AProjectile>(ProjectileClass,SpawnLocaltion,SpawnRotation);
	if (Projectile)
	{
		//设置弹丸是谁发射的，即设置弹丸的主人
		Projectile->SetOwner(this);
	}

}

void ABasePawn::HandleDestruction()
{
	//生成死亡粒子效果。
	if (DeathEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DeathEffect, GetActorLocation(), GetActorRotation());

	}
	//播放死亡音效
	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), DeathSound, GetActorLocation());
	}
	//开启死亡摄像机晃动
	if (DeathCameraShakeClass)
	{

		if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			PlayerController->ClientStartCameraShake(DeathCameraShakeClass);

		}
	}
	//调用生成随机道具
	if (ItemPool)
	{
		UItemFunctionLibrary::SpawnRandomItem(this, ItemPool, this->GetActorTransform());
	}
	
}