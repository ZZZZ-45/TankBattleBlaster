// Fill out your copyright notice in the Description page of Project Settings.


#include "AITank.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "BattleBlasterGameInstance.h"

AAITank::AAITank()
{
	
}

void AAITank::BeginPlay()
{
	Super::BeginPlay();
	Tank = Cast<ATank>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn());
	// 假设你创建的 DataAsset 名字叫 DA_MapData（在内容浏览器里看到的资产名）
	FPrimaryAssetId MapId(TEXT("MapPrimaryDataAsset"), TEXT("DA_DefaultMap"));
	// 先检查这个 ID 是否被 Asset Manager 认知
	// 获取资产路径
	FSoftObjectPath MapPath = UAssetManager::Get().GetPrimaryAssetPath(MapId);

	// 尝试加载
	UMapPrimaryDataAsset* LoadedMap = Cast<UMapPrimaryDataAsset>(MapPath.TryLoad());

	if (LoadedMap)
	{
		FireRange = LoadedMap->AITankFireRange;
		FireRate = LoadedMap->AITankFireRate;
	}
	//获得定时器管理对象
	FTimerHandle FireTimerHandle;
	//设置定时任务是否开火。
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AAITank::CheckFireCondition, FireRate, true);
	
}

void AAITank::Tick(float DeltaTime)
{
	SetIsRotation();
	if (IsRotator)
	{
		RotateTurret(Tank->GetActorLocation());
		
	}
}
//是否要开火
void AAITank::CheckFireCondition()
{
	if (IsRotator && Tank->IsAlive)
	{
		Fire();
	}


}

bool AAITank::IsInFireRang()
{
	if (Tank)
	{
		return FireRange>= FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
	}
	return false;
}

void AAITank::HandleDestruction()
{
	Super::HandleDestruction();
	Destroy();

}
void AAITank::SetIsRotation()
{
	if (IsInFireRang())
	{
		//击中结果
		FHitResult HitResult;//包含碰撞检测所有细节的结构体 (Struct)。

		// 1. 定义起点和终点
		FVector Start = GetActorLocation();
		FVector ATankVector = Tank->GetActorLocation();
		FVector End = Start + ((ATankVector - Start).GetSafeNormal() * FireRange); //射程范围长

		// 2. 设置追踪参数（可选）
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this); // 忽略自身，防止射线从内部撞击自己

		//3
		bool bHit = GetWorld()->LineTraceSingleByChannel(
			HitResult,
			Start,
			End,
			ECC_Visibility,
			Params
		);
		// 4. 处理命中逻辑
		if (bHit)
		{
			AActor* HitActor = HitResult.GetActor();
			ATank* PlayerTank = Cast<ATank>(HitActor);
			if (PlayerTank)
			{
				IsRotator = true;
				return;
			}
		}
	}
	IsRotator = false;
}