// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h" // 提供 UButton 的完整定义
#include "Components/TextBlock.h"
#include "PauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

    // 名字必须和 Widget Blueprint 里的按钮名完全一致
    //继续游戏按钮
    UPROPERTY(meta = (BindWidget))
    UButton* ContinuePlayButton;
    //返回主菜单按钮
    UPROPERTY(meta = (BindWidget))
    UButton* ReturnMainMenuButton;
    //存档按钮
    UPROPERTY(meta = (BindWidget))
    UButton* RecordButton;
    //退出游戏按钮
    UPROPERTY(meta = (BindWidget))
    UButton* QuitButton;
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UTextBlock* RecordMessageTextBlock;
    // 要进入的游戏关卡名,用于返回主界面
    UPROPERTY(EditAnywhere, Category = "Menu")
    FName GameLevelName = TEXT("MainMenu");
    //本类绑定给按钮用的内部回调，外界请通过点击按钮来触发它，不要直接调用
private:
    UFUNCTION()
    void OnContinuePlayClicked();

    UFUNCTION()
    void OnReturnMainMenuClicked();

    UFUNCTION()
    void OnRecordClicked();

    UFUNCTION()
    void OnRQuitClicked();

    UFUNCTION()
    void SetNullText();
};
