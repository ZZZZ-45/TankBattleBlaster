// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"
#include "Tank.h"
#include "AITank.h"
#include "BattleBlasterGameInstance.h"
// Sets default values
AProjectile::AProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	SetRootComponent(ProjectileMesh);
	ProjectileMovementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComp"));
	TrailParticles = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailParticles"));
	TrailParticles->SetupAttachment(ProjectileMesh);

}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	//播放弹丸发射声音
	if (LaunchSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), LaunchSound, GetActorLocation());
	}
	// 假设你创建的 DataAsset 名字叫 DA_MapData（在内容浏览器里看到的资产名）
	FPrimaryAssetId MapId(TEXT("MapPrimaryDataAsset"), TEXT("DA_DefaultMap"));
	// 先检查这个 ID 是否被 Asset Manager 认知
	// 获取资产路径
	FSoftObjectPath MapPath = UAssetManager::Get().GetPrimaryAssetPath(MapId);

	// 尝试加载
	UMapPrimaryDataAsset* LoadedMap = Cast<UMapPrimaryDataAsset>(MapPath.TryLoad());
	UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld());
	if (!GameInstance)
	{
		return;
	}
	UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
	if (!BattleBlasterGameInstance)
	{
		return;
	}

	if (LoadedMap)
	{
		if (!Cast<ATank>(GetOwner()))
		{
			if (Cast<AAITank>(GetOwner()))
			{
				Damage = LoadedMap->AITankDefaultDamage;
				Damage = Damage + BattleBlasterGameInstance->CurrentVictoryNum * LoadedMap->EnemyHarmAddNum* LoadedMap->AITankAddMultiple;
			}
			else 
			{
				Damage = LoadedMap->TowerDefaultDamage;
				Damage = Damage + BattleBlasterGameInstance->CurrentVictoryNum * LoadedMap->EnemyHarmAddNum* LoadedMap->TowerAddMultiple;
			
			}

		}
		else
		{
			Damage = LoadedMap->TankDefaultDamage;
			
		}
	}
	
	//创建弹丸的碰撞委托。触发后又会触发主人定义中的伤害委托。
	ProjectileMesh->OnComponentHit.AddDynamic(this,&AProjectile::OnHit);
	
}

// Called every frame（并未使用）
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
//委托调用的函数
void AProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

	if (AActor* MyOwner = GetOwner())
	{
		//弹丸击中对象有效&&不是击中主人&&不是击中弹丸
		if (OtherActor && OtherActor != MyOwner && OtherActor!=this)
		{
			//委托触发事件
			UGameplayStatics::ApplyDamage(OtherActor,Damage,//（伤害值）
				MyOwner->GetInstigatorController(),//获取“拥有者 Actor”的引发者控制器（Instigator Controller）追踪“是谁造成了这件事”
				this,
				UDamageType::StaticClass()
				);


			//有击中粒子特效就触发
			if (HitParticles)
			{	
				//生成命中粒子效果。
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitParticles, GetActorLocation(),GetActorRotation());

			}
			if (HitSound)
			{
				//播放击中音效
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitSound, GetActorLocation());
			}

		}
	}
	Destroy();
}

