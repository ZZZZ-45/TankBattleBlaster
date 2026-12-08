// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemRotationComp.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values for this component's properties
UItemRotationComp::UItemRotationComp()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UItemRotationComp::BeginPlay()
{
	Super::BeginPlay();
	// ...
	
}


// Called every frame
void UItemRotationComp::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FRotator CurrentRotation = GetOwner()->GetActorRotation();
	//  平滑插值
   // 参数：当前旋转, 目标旋转, 帧时间 (DeltaTime), 旋转速度 (InterpSpeed)
	FRotator Tragger = FRotator(0.0f, CurrentRotation.Yaw + 90, 0.0f);
	FRotator NewRotation = UKismetMathLibrary::RInterpTo(CurrentRotation, Tragger, DeltaTime, 1.0f);
	GetOwner()->SetActorRotation(NewRotation);
	// ...
}

