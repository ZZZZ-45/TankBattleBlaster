// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "BattleBlasterGameInstance.h"
#include "TankPersistentData.h"
#include "PlayerTankSaveGame.h"

ATank::ATank()
{
	SpringArmComp=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	CameraComp=CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp);
	CapsuleComp->SetCollisionProfileName(TEXT("Pawn"));
	CapsuleComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	// 无论是否碰撞都强制生成
	SpawnCollisionHandlingMethod = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();
	//初始化参考速度
	CTankSpeed = TankSpeed;
	AccelerateSpeed = TankSpeed * 1.5;
	CurrentProjectileNum = MaxProjectileNum;
	

	HealthComp = FindComponentByClass<UHealthrComponent>();
	if (HealthComp)
	{
		// 成功获取到组件
		HealthComp->SetPlayerHealthBar();
		HealthComp->BattleBlasterGameMode->UpdateProjectileHUD(CurrentProjectileNum, MaxProjectileNum);
	}
	//设置玩家是否可控制输入
	SetPlayerEnabled(false);
	FTimerHandle ProjectileTimerHandle;
	GetWorldTimerManager().SetTimer(ProjectileTimerHandle, this, &ATank::AddProjectileNum, AddProjectileTime, true);
	if (BaseRotatorAudioComp && MoveAudioComp && TurretRotatorAudioComp)
	{
		MoveAudioComp->Stop();
		BaseRotatorAudioComp->Stop();
		TurretRotatorAudioComp->Stop();
	}

	UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(UGameplayStatics::GetGameInstance(this));
	ABattleBlasterGameMode* GameMode = Cast< ABattleBlasterGameMode>(UGameplayStatics::GetGameMode(this));

	FString SlotName = FString::Printf(TEXT("PlayerSlot"));
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UPlayerTankSaveGame* SaveInst = Cast<UPlayerTankSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (SaveInst && !(SaveInst->PlayerPlayGameSaveTArray.IsEmpty()))
		{
			TArray<FPlayerPlayGameSaveDataStruct>& Array = SaveInst->PlayerPlayGameSaveTArray;

			int32 Save = BattleBlasterGameInstance->SelectSave;
			if (Save != -1)
			{
				//存档玩家最大生命值
				HealthComp->MaxHealth = Array[Save].RecordPlayerMaxHealth;
				//存档玩家当前生命值
				HealthComp->CurrentHealth = Array[Save].RecordPlayerCurrentHealth;
				//存档玩家当前弹丸数量值
				MaxProjectileNum = Array[Save].RecordMaxProjectileNum;
				GameMode->UpdateHUD(HealthComp->CurrentHealth, HealthComp->MaxHealth);
				GameMode->UpdateProjectileHUD(CurrentProjectileNum, MaxProjectileNum);

			}
		}
	}
	
	//游戏胜利时加载前一关数据
	if (BattleBlasterGameInstance->IsUpdatePersistentData)
	{
		FTankPersistentData& Data = BattleBlasterGameInstance->GetPersistentData();
		HealthComp->CurrentHealth = Data.Health;
		HealthComp->MaxHealth = Data.MaxHealth;
		MaxProjectileNum = Data.ProjectileNum;
		BattleBlasterGameInstance->IsUpdatePersistentData = false;
		GameMode->UpdateHUD(HealthComp->CurrentHealth, HealthComp->MaxHealth);
		GameMode->UpdateProjectileHUD(CurrentProjectileNum, MaxProjectileNum);

	}

	
}





// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (PlayerController)
	{
		//开启上半身旋转
		FHitResult Result;//摄像机与鼠标两点之间射线的碰撞检测到的物体
		PlayerController->GetHitResultUnderCursor(ECC_Visibility,false, Result);
		ABasePawn::RotateTurret(Result.ImpactPoint);//传递鼠标点的坐标

	}


}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//获得玩家控制器
	PlayerController = Cast<APlayerController>(Controller);
	if (PlayerController)
	{
		if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* EnhancedISubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				//添加激活IMC
				EnhancedISubsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}

	}
	if (UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//移动行为绑定
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATank::MoveInput);
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Started, this, &ATank::PlayMoveSound);
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Completed, this, &ATank::StopMoveSound);
		//坦克的旋转。
		EnhancedInputComp->BindAction(BaseAction, ETriggerEvent::Triggered, this, &ATank::BaseInput);
		EnhancedInputComp->BindAction(BaseAction, ETriggerEvent::Started, this, &ATank::PlayBaseRotatorSound);
		EnhancedInputComp->BindAction(BaseAction, ETriggerEvent::Completed, this, &ATank::StopBaseRotatorSound);
		
		EnhancedInputComp->BindAction(FireAction, ETriggerEvent::Started, this, &ATank::FireInput);
		EnhancedInputComp->BindAction(AccelerateAction, ETriggerEvent::Triggered, this, &ATank::AccelerateInput);
		EnhancedInputComp->BindAction(AccelerateAction, ETriggerEvent::Completed, this, &ATank::AccelerateEndInput);
		//打开关闭暂停菜单
		EnhancedInputComp->BindAction(PauseAction, ETriggerEvent::Started, this, &ATank::TogglePauseMenu);
	}

}

void ATank::TogglePauseMenu()
{
	//获取玩家控制器
	APlayerController* PC = Cast<APlayerController>(GetController()); // 引擎基类
	if (!PC) return;
	//检查 PauseMenuInstance 是否有效，并且它是否已经在屏幕视口中（IsInViewport）。
	const bool bOpen = PauseMenuInstance && PauseMenuInstance->IsInViewport();

	if (!bOpen)
	{
		if (!PauseMenuInstance && PauseMenuClass)
		{
			PauseMenuInstance = CreateWidget<UUserWidget>(PC, PauseMenuClass);
		}
		if (!PauseMenuInstance) return;
		//将 UI 添加到屏幕。参数 10 是 Z-Order（层级）。数字越大越靠前，保证暂停菜单不会被其他血条或 HUD 挡住。
		PauseMenuInstance->AddToViewport(10);
		//允许游戏操作和 UI 操作同时进行。
		FInputModeGameAndUI Mode;
		//将键盘焦点给到菜单，这样按方向键或回车时 UI 会有反应
		Mode.SetWidgetToFocus(PauseMenuInstance->TakeWidget());
		//允许鼠标移出游戏窗口
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->SetShowMouseCursor(true);
		//暂停游戏，并不会暂停输入
		PC->SetPause(true);
	}
	else
	{
		//将 UI 从屏幕移除
		PauseMenuInstance->RemoveFromParent();
		//剥夺 UI 的输入权限
		PC->SetInputMode(FInputModeGameOnly());
		//关闭鼠标显示
		//PC->SetShowMouseCursor(false);
		//开启游戏
		PC->SetPause(false);
	}
}


void ATank::MoveInput(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>();
	FVector DeltaLocation = FVector(0, 0, 0);
	DeltaLocation.X = TankSpeed*InputValue*GetWorld()->GetDeltaSeconds();
	AddActorLocalOffset(DeltaLocation,true);//局部空间移动
}
void ATank::PlayMoveSound()
{
	if (MoveAudioComp)
	{
		
		MoveAudioComp->Play();
	}

}
void ATank::StopMoveSound()
{
	if (MoveAudioComp)
	{
		// 参数：淡出时长(秒)，目标音量(0.0为静音)，曲线类型
		MoveAudioComp->FadeOut(0.3f, 0.0f);
	}
	
}

void ATank::PlayBaseRotatorSound()
{
	if (BaseRotatorAudioComp)
	{
		BaseRotatorAudioComp->Play();
	}
}

void ATank::StopBaseRotatorSound()
{
	if (BaseRotatorAudioComp)
	{
		BaseRotatorAudioComp->FadeOut(0.3f, 0.0f);
	}
}

void ATank::ChangePlayerFTransform(FTransform transform)
{
	SetActorTransform(transform);
}



void ATank::BaseInput(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>();
	FRotator DeltaRotator = FRotator(0, 0, 0);
	DeltaRotator.Yaw=TankTurn* InputValue * GetWorld()->GetDeltaSeconds();
	AddActorLocalRotation(DeltaRotator,true);//局部空间旋转
}
//开火逻辑
void ATank::FireInput()
{
	// 如果当前不能开火，直接返回，什么都不做
	if (!(bCanFire && CurrentProjectileNum>0)) return;
	Fire();
	//减少弹丸数
	CurrentProjectileNum--;
	HealthComp->BattleBlasterGameMode->UpdateProjectileHUD(CurrentProjectileNum,MaxProjectileNum);
	// 开火后，把锁关上
	bCanFire = false;
	// 设置一个 2 秒的计时器，2 秒后调用 ResetFire 函数
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ATank::ResetFire, FireTime, false);
}
// 2 秒后计时器会调用这个函数，把锁打开
void ATank::ResetFire()
{
	bCanFire = true;
	
}
//坦克加速逻辑
void ATank::AccelerateInput()
{
	TankSpeed=AccelerateSpeed;
}
void ATank::AccelerateEndInput()
{
	TankSpeed = CTankSpeed;
}

//设置玩家是否输入
void ATank::SetPlayerEnabled(bool Enabled)
{
	if (PlayerController) 
	{
		if (Enabled)
		{
			EnableInput(PlayerController);
		}
		else 
		{
			DisableInput(PlayerController);
		}
		PlayerController->bShowMouseCursor = Enabled;
	}
	
	
}

void ATank::AddProjectileNum()
{

	if (CurrentProjectileNum < MaxProjectileNum )
	{
		//添加导弹数
		CurrentProjectileNum++;
		HealthComp->BattleBlasterGameMode->UpdateProjectileHUD(CurrentProjectileNum, MaxProjectileNum);
	}
}



//玩家死亡
void ATank::HandleDestruction()
{
	Super::HandleDestruction();//生成粒子，音效，摄像头晃动。
	SetActorHiddenInGame(true);//游戏运行时（Play 模式下）隐藏该 Actor 及其所有组件，使其不再被渲染显示。
	SetActorTickEnabled(false);//禁用tick即上半身旋转。
	SetPlayerEnabled(false);//禁用输入。
	IsAlive = false;//
}



