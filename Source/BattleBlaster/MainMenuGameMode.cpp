// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuGameMode.h"
#include "MainMenuPlayerController.h"
#include "GameFramework/GameModeBase.h" 

AMainMenuGameMode::AMainMenuGameMode()
{
    DefaultPawnClass = nullptr;
    //指定本局游戏默认使用你自定义的 AMainMenuPlayerController 来作为玩家的控制器。
    PlayerControllerClass = AMainMenuPlayerController::StaticClass();
}