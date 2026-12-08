// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h" // 提供 UButton 的完整定义
#include "Components/ComboBoxString.h"
#include "Components/TextBlock.h"
#include "MainMenuWidget.generated.h"

UCLASS()
class BATTLEBLASTER_API UMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

    // 名字必须和 Widget Blueprint 里的按钮名完全一致
    //开始游戏按钮
    UPROPERTY(meta = (BindWidget))
    UButton* StartButton;
    //退出游戏按钮
    UPROPERTY(meta = (BindWidget))
    UButton* QuitButton;
    //存档下拉框
    UPROPERTY(meta = (BindWidget))
    UComboBoxString* SaveComboBox;
    //存档名字
    UPROPERTY(meta = (BindWidgetOptional))   // 可选：WBP 里没有这个控件也不会报错
    UTextBlock* SaveInfoText;
    //删除存档按钮
    UPROPERTY(meta = (BindWidget))
    UButton* DeleteButton;

   
    // 要进入的游戏关卡名
    UPROPERTY(EditAnywhere, Category = "Menu")
    FName GameLevelName = TEXT("Level_1");
//本类绑定给按钮用的内部回调，外界请通过点击按钮来触发它，不要直接调用
private:
    UFUNCTION()
    void OnStartClicked();

    UFUNCTION()
    void OnQuitClicked();

    UFUNCTION()
    void OnDeleteClicked();

    UFUNCTION()
    void OnSaveSelected(FString SelectedItem, ESelectInfo::Type SelectionType);

    TMap<FString, int32> OptionToSlot;     // 下拉选项文本 -> 存档槽位名
    const FString NewGameOption = TEXT("新游戏");

    void RefreshSaveList();

};
