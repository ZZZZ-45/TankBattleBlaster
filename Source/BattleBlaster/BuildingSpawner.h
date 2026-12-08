// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "BuildingSpawner.generated.h"

UCLASS()
class BATTLEBLASTER_API ABuildingSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABuildingSpawner();
	//放置最终胜利模块
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<AActor> VictoryBuildingClass;
	//放置玩家出生点
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<AActor> PlayerStartClass;
	//放置AITank
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<AActor> AITankClass;
	//放置炮塔
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<AActor> TowerClass;
	//默认场景根组件
	UPROPERTY(EditAnywhere)
	USceneComponent* DefaultSceneRoot;
	//放置墙壁地板模块组件
	UPROPERTY(EditAnywhere)
	UInstancedStaticMeshComponent* BuildingMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	//跟新导航网格的体积
	void UpdateNavBounds(int16 Length);
	//批量生成Class
	void SpawnBPClass(TSubclassOf<AActor> actor,TArray<FTransform> transforms);

};
