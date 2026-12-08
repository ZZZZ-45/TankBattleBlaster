// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingSpawner.h"
#include "BattleBlasterGameInstance.h"
#include "Kismet/GamePlayStatics.h"
#include "BattleBlasterGameMode.h"
#include "Tank.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavigationSystem.h"
#include "EngineUtils.h"
#include "Components/BrushComponent.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"

// Sets default values
ABuildingSpawner::ABuildingSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);
	BuildingMesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BuildingMesh"));
	BuildingMesh->SetupAttachment(DefaultSceneRoot);
}

// Called when the game starts or when spawned
void ABuildingSpawner::BeginPlay()
{
	Super::BeginPlay();
	// 假设你创建的 DataAsset 名字叫 DA_MapData（在内容浏览器里看到的资产名）
	FPrimaryAssetId MapId(TEXT("MapPrimaryDataAsset"), TEXT("DA_DefaultMap"));
	// 先检查这个 ID 是否被 Asset Manager 认知
	// 获取资产路径
	FSoftObjectPath MapPath = UAssetManager::Get().GetPrimaryAssetPath(MapId);

	// 尝试加载
	UMapPrimaryDataAsset* LoadedMap = Cast<UMapPrimaryDataAsset>(MapPath.TryLoad());

	if (!LoadedMap)
	{
		return;
	}
	//获得并设置迷宫长度
	int32 MapLength = LoadedMap->SetMapLength(this);
	//获得迷宫二维数组
	LoadedMap->SetMapArray();
	TArray<TArray<char>> MapArray = LoadedMap->GetMapArray();
	
	float ScaleFactor = static_cast<float>(MapLength);  // 设置缩放因子
	float ReferenceLocation = (ScaleFactor / 2.0f) * 400.0f;
	if (BuildingMesh)//放置地板和墙体
	{//_____________________________________________________________________________________________________
		
		// 2. 添加一个实例，传入它的位置、旋转、缩放                                                            设置缩放1,1,1对应400，400，400
		FTransform FloorInstanceTransform = FTransform(FRotator(0.0f, 0.0f, 0.0f),//旋转
													   FVector(0.0f, 0.0f, 0.0f),//位置
													   FVector(ScaleFactor, ScaleFactor, 0.25f));//缩放

		// bWorldSpace 设为 true 表示使用世界坐标，false 则相对于组件自身放置地板
		BuildingMesh->AddInstance(FloorInstanceTransform, /*bWorldSpace=*/true);
		//______________________________________________________________________________________________________

		

		//放置玩家和胜利模块——————————————————————————————————————————————————————
		if (PlayerStartClass && VictoryBuildingClass)
		{
			// 1. 获取当前世界
			UWorld* World = GetWorld();
			if (World)
			{
				// 2. 准备生成参数（可选，但推荐）
				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = this; // 将当前 Actor 设为拥有者
				SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; // 忽略碰撞，强制生成
				
				//3. 生成最终胜利模块实例他的位置参数200，200，200
				AActor* VictoryActor = World->SpawnActor<AActor>(
					VictoryBuildingClass, // 要生成的类
					FVector(ReferenceLocation - 600.0f, ReferenceLocation - 600.0f, 300.0f),   // 位置
					FRotator(0.0f, 0.0f, 0.0f),//旋转
					SpawnParams       // 参数
				);
				//4. 生成玩家出生点实例
				AActor* PlayerStartActor = World->SpawnActor<AActor>(
					PlayerStartClass, // 要生成的类
					FVector(600.0f-ReferenceLocation , 600.0f- ReferenceLocation, 261.0f),   // 位置
					FRotator(0.0f, 0.0f, 0.0f),//旋转
					SpawnParams       // 参数
				);
				
			}
		}
		
			//______________________________________________________________________________________________________________________
		// 创建数组来存储每个墙壁,炮塔,AITank实例的变换————————————————————————————————
		TArray<FTransform> WallTransforms;//'9'
		TArray<FTransform> TowerTransforms;//'8'
		TArray<FTransform> AITankTransforms;//'7'
		int32 Length = MapLength * MapLength;
		//原比例中以 （MapLength-2） * （MapLength-2）为参考
		WallTransforms.SetNum(Length * 0.35+ MapLength*4);//因为最大为35%的墙体
		TowerTransforms.SetNum(Length * 0.05);//因为最大为5%的炮塔
		AITankTransforms.SetNum(Length * 0.10);//因为最大10%的AITank
		int32 b = 0, t = 0, a = 0;
		for (int32 i = 0;i < Length;i++)
		{
			int x = i / MapLength;
			int y = i % MapLength;
			if (MapArray[x][y] == '9')
			{
				//UE编辑器中设定好的数据
				FVector Location(x * 400.0f - ReferenceLocation + 200, y * 400.0f - ReferenceLocation + 200, 100.0f);
				FRotator Rotation(0.0f, 0.0f, 0.0f);
				FVector Scale(1.0f, 1.0f, 1.0f);
				WallTransforms[b] = FTransform(Rotation, Location, Scale);
				b++;
			}
			else if (MapArray[x][y] == '8')
			{
				FVector Location(x * 400.0f - ReferenceLocation + 200, y * 400.0f - ReferenceLocation + 200, 100.0f);
				FRotator Rotation(0.0f, 0.0f, 0.0f);
				FVector Scale(1.0f, 1.0f, 1.0f);
				TowerTransforms[t] = FTransform(Rotation, Location, Scale);
				t++;
				UE_LOG(LogTemp, Warning, TEXT("TowerLocal: %s"), *Location.ToString());
			}
			else if (MapArray[x][y] == '7')
			{
				FVector Location(x * 400.0f - ReferenceLocation + 200, y * 400.0f - ReferenceLocation + 200, 100.0f);
				FRotator Rotation(0.0f, 0.0f, 0.0f);
				FVector Scale(1.0f, 1.0f, 1.0f);
				AITankTransforms[a] = FTransform(Rotation, Location, Scale);
				a++;
			}

		}
		WallTransforms.SetNum(b);
		TowerTransforms.SetNum(t);
		AITankTransforms.SetNum(a);
		//调用更新导航网格的函数
		UpdateNavBounds(MapLength);
		// ... 往 WallTransforms 里填充多个墙壁FTransform ...
		BuildingMesh->AddInstances(WallTransforms, /*bShouldReturnIndices=*/false, /*bWorldSpace=*/true);
		if (TowerClass && AITankClass)
		{
			SpawnBPClass(TowerClass, TowerTransforms);
			SpawnBPClass(AITankClass, AITankTransforms);
		}
		
		//——————————————————————————————————————
	}
	//清空数据资产中的迷宫数组
	LoadedMap->ClearMapArray();

	//
	if (AGameModeBase* GameMode = UGameplayStatics::GetGameMode(GetWorld()))
	{
		ABattleBlasterGameMode* BattleBlasterGameMode = Cast<ABattleBlasterGameMode>(GameMode);
		if (BattleBlasterGameMode)
		{
			BattleBlasterGameMode->MovePlayer(ReferenceLocation);
			BattleBlasterGameMode->ShowWidget();

		}
	}

}
//批量生成蓝图Class
void ABuildingSpawner::SpawnBPClass(TSubclassOf<AActor> actor,TArray<FTransform> transforms)
{
	for (const FTransform& Transform : transforms) // 循环变换数组
	{
		if (IsValid(actor)) // 最好先判断类是否有效
		{
			FActorSpawnParameters SpawnParams;
			// 注意：SpawnActor 的重载很多，这里使用传入 Transform 的版本
			AActor* NewActor = GetWorld()->SpawnActor<AActor>(
				actor,
				Transform.GetLocation(),
				Transform.Rotator(),
				SpawnParams
			);
			// 如果需要缩放，可能需要在 Spawn 后单独设置
			if (NewActor) NewActor->SetActorScale3D(Transform.GetScale3D());
		}
	}
}





// Called every frame
void ABuildingSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABuildingSpawner::UpdateNavBounds(int16 Length)
{
	// 假设地图中心点在原点 (0,0,0),增加高度以贴合地图
	FVector MapCenter(0.0f, 0.0f, 100.0f);

	// 假设你的地图长宽是 4000，高是 1000（这是总尺寸，不是半径）
	FVector MapSize(Length*400.0f, Length*400.0f, 500.0f);

	// 直接用中心点和半尺寸（Extent = Size / 2）来构建 FBox
	FBox TotalBounds = FBox::BuildAABB(MapCenter, MapSize * 0.5f);

	// 注意：ExpandBy 是向四周扩展，如果上面写死了尺寸，这行其实可以删掉了。
	// 如果你非要留余量，比如四周再扩 500，可以写：
	// TotalBounds = TotalBounds.ExpandBy(FVector(500.0f, 500.0f, 200.0f));

	if (!TotalBounds.IsValid) return;

	//找到放置在地图中的导航网格
	ANavMeshBoundsVolume* NavVolume = nullptr;
	for (TActorIterator<ANavMeshBoundsVolume> Nav(GetWorld()); Nav; ++Nav)
	{
		NavVolume = *Nav;
		break;
	}
	//动态移动与缩放 (核心逻辑)
	NavVolume->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	const FVector LocalExtent = NavVolume->GetBrushComponent()->CalcBounds(FTransform::Identity).BoxExtent;
	if (LocalExtent.GetMin() <= KINDA_SMALL_NUMBER) return;

	const FVector TargetExtent = TotalBounds.GetExtent();
	NavVolume->SetActorLocation(TotalBounds.GetCenter());
	NavVolume->SetActorRotation(FRotator::ZeroRotator);
	NavVolume->SetActorScale3D(TargetExtent / LocalExtent);
	
	//通知导航系统更新
	if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		NavSys->OnNavigationBoundsUpdated(NavVolume);
	}
}


