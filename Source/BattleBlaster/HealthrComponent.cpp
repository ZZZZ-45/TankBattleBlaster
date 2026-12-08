// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthrComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Tank.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"
#include "AITank.h"
#include "BattleBlasterGameInstance.h"

// Sets default values for this component's properties
UHealthrComponent::UHealthrComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	// ...
}


// Called when the game starts
void UHealthrComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
	//伤害事件（OnTakeAnyDamage）属于“Actor”（角色/实体）这个级别，“嘿，当你受到伤害的时候，请通知我一下，让我来处理扣血逻辑。
	GetOwner()->OnTakeAnyDamage.AddDynamic(this,&UHealthrComponent::OnDamageTaken);
	//初始化游戏模式
	if (AGameModeBase* GameMode = UGameplayStatics::GetGameMode(GetWorld()))
	{
		BattleBlasterGameMode=Cast<ABattleBlasterGameMode>(GameMode);
	}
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
	// 假设你创建的 DataAsset 名字叫 DA_MapData（在内容浏览器里看到的资产名）
	FPrimaryAssetId MapId(TEXT("MapPrimaryDataAsset"), TEXT("DA_DefaultMap"));
	// 先检查这个 ID 是否被 Asset Manager 认知
	// 获取资产路径
	FSoftObjectPath MapPath = UAssetManager::Get().GetPrimaryAssetPath(MapId);

	// 尝试加载
	UMapPrimaryDataAsset* LoadedMap = Cast<UMapPrimaryDataAsset>(MapPath.TryLoad());

	if (LoadedMap)
	{
		if (!Cast<ATank>(GetOwner()))
		{
			
			if (Cast<AAITank>(GetOwner()))
			{
				MaxHealth = LoadedMap->AITankDefaultHealth;
				MaxHealth = MaxHealth + BattleBlasterGameInstance->CurrentVictoryNum * LoadedMap->EnemyHealthAddNum* LoadedMap->AITankAddMultiple;
			}
			else
			{
				MaxHealth = LoadedMap->TowerDefaultHealth;
				MaxHealth = MaxHealth + BattleBlasterGameInstance->CurrentVictoryNum * LoadedMap->EnemyHealthAddNum* LoadedMap->TowerAddMultiple;
			}
		}
		else
		{
			MaxHealth = LoadedMap->TankDefaultHealth;
		}
	}
	//初始化当前生命值
	CurrentHealth = MaxHealth;

}


// Called every frame
void UHealthrComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
//用于Player初始化生命进度条
void UHealthrComponent::SetPlayerHealthBar()
{
	if (BattleBlasterGameMode)
	{
		BattleBlasterGameMode->UpdateHUD(CurrentHealth, MaxHealth);
	}
	
}

//委托函数
void UHealthrComponent::OnDamageTaken(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage > 0)
	{
		CurrentHealth -= Damage;
		if (Cast<ATank>(DamagedActor))
		{
			BattleBlasterGameMode->UpdateHUD(CurrentHealth, MaxHealth);
		}
		//当当前生命值为0时触发对应主人的销毁函数
		if (CurrentHealth <= 0)
		{
			if (BattleBlasterGameMode)
			{
				BattleBlasterGameMode->ActorDied(DamagedActor);
			}
			
			
		}

	}


}

