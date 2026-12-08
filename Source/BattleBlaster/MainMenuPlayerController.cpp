// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuPlayerController.h"
#include "MainMenuWidget.h"
#include "Blueprint/UserWidget.h" 

void AMainMenuPlayerController::BeginPlay()
{
    Super::BeginPlay();
    //只要不是本地控制器，或者没有配置菜单类，就什么都不做”。
    if (!IsLocalController() || !MainMenuClass)
    {
        return;
    }
	//创建菜单 UI 控件的实例，并把它加入到屏幕上显示出来
    MainMenuInstance = CreateWidget<UMainMenuWidget>(this, MainMenuClass);
    if (MainMenuInstance)
    {
        //把已经创建好的主菜单控件实例，实际绘制到游戏屏幕上，让它变得可见并可交互。
        MainMenuInstance->AddToViewport();
      
        //将玩家的输入完全交给主菜单 UI 处理，同时确保鼠标光标可见，以便玩家能够点击按钮。
        //仅 UI”输入模式对象
        FInputModeUIOnly InputMode;
        //这里把焦点设置为主菜单控件本身
        InputMode.SetWidgetToFocus(MainMenuInstance->TakeWidget());
        //设置鼠标的锁定行为。DoNotLock 表示不把鼠标限制在游戏视口内
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        //把上面配置好的“仅 UI”模式应用到当前 PlayerController 上，让设置真正生效。
        SetInputMode(InputMode);

        bShowMouseCursor = true;
    }
}
