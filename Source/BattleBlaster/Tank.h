// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "HealthrComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "Tank.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATank : public ABasePawn
{
	GENERATED_BODY()
	
public:
	ATank();
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> PauseMenuClass;

	UPROPERTY()
	UUserWidget* PauseMenuInstance = nullptr;

	UPROPERTY(VisibleAnywhere,Category="Custom")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	UCameraComponent* CameraComp;
	//默认IMC
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* DefaultMappingContext;
	//打开关闭暂停菜单
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* PauseAction;
	//坦克底座前后移动行为
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;
	//坦克加速
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* AccelerateAction;
	//坦克旋转行为
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* BaseAction;
	//坦克发射行为
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* FireAction;
	//坦克底座旋转度数的大小
	UPROPERTY(EditAnywhere, Category = "Custom")
	float TankTurn = 90;
	//坦克最大弹丸数量默认10，可自设
	UPROPERTY(EditAnywhere, Category = "Custom")
	float MaxProjectileNum = 10.0f;
	//坦克当前弹丸数量
	UPROPERTY(VisibleAnywhere, Category = "Custom")
	float CurrentProjectileNum;
	//坦克底座前后移动速度
	UPROPERTY(EditAnywhere, Category = "Custom")
	float TankSpeed = 300;
	//用于加速结束时的恢复标量
	float CTankSpeed;
	//加速速度
	float AccelerateSpeed;
	//玩家控制器
	class APlayerController* PlayerController;
	//获取玩家的生命值组件
	UPROPERTY(VisibleAnywhere)
	UHealthrComponent* HealthComp;
	//判断玩家是否存活。
	bool IsAlive = true;
	// 用于保存开火计时器句柄
	FTimerHandle FireTimerHandle;
	//开火间隔时间
	UPROPERTY(EditAnywhere, Category = "Custom")
	float FireTime = 1.0f;
	// 记录当前是否可以开火
	bool bCanFire = true;
	//弹丸添加间隔时间
	UPROPERTY(EditAnywhere, Category = "Custom")
	float AddProjectileTime = 5.0f;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//玩家死亡逻辑
	void HandleDestruction();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//打开关闭暂停菜单逻辑
	UFUNCTION(BlueprintCallable)
	void TogglePauseMenu();
	//坦克底座前后移动逻辑
	void MoveInput(const FInputActionValue& Value);
	//坦克底座旋转逻辑
	void BaseInput(const FInputActionValue& Value);
	//坦克发射逻辑
	void FireInput();
	//坦克加速逻辑
	void AccelerateInput();
	//坦克结束加速恢复速度逻辑
	void AccelerateEndInput();
	// 计时器会调用这个函数，把锁打开
	void ResetFire();
	//禁用玩家输入
	void SetPlayerEnabled(bool Enabled);
	//增加弹丸数量
	void AddProjectileNum();
	//播放移动音频
	void PlayMoveSound();
	//停止播放移动音频
	void StopMoveSound();
	//播放坦克旋转音频
	void PlayBaseRotatorSound();
	//停止播放坦克旋转音频
	void StopBaseRotatorSound();
	//移动玩家位置到指定地点
	void ChangePlayerFTransform(FTransform transform);

};
