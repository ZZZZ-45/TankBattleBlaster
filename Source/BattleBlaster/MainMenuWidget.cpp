// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/ComboBoxString.h"
#include "Components/TextBlock.h"
#include "BattleBlasterGameInstance.h"
#include "PlayerTankSaveGame.h"


//在 UI 控件被创建并加入屏幕后，为它们绑定点击事件的处理函数
void UMainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (StartButton)
    {
        StartButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnStartClicked);
    }
    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitClicked);
    }
    if (SaveComboBox)
    {
        SaveComboBox->OnSelectionChanged.AddDynamic(this, &UMainMenuWidget::OnSaveSelected);
        RefreshSaveList();
    }
    if (DeleteButton)
    {
        DeleteButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnDeleteClicked);
    }


}

void UMainMenuWidget::OnStartClicked()
{
    //获取当前这个 UI 控件所属的玩家控制器（PlayerController）
    if (APlayerController* PC = GetOwningPlayer())
    {
		UE_LOG(LogTemp, Log, TEXT("Start button clicked."));
        // 在 OpenLevel 之前切回游戏输入模式,把玩家从“菜单操作状态”切换回“游戏操作状态
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }

    UGameplayStatics::OpenLevel(this, GameLevelName);
}

void UMainMenuWidget::OnQuitClicked()
{
    //请求退出当前游戏关闭整个应用程序。
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UMainMenuWidget::RefreshSaveList()
{
    //清空旧数据 
    SaveComboBox->ClearOptions();
    OptionToSlot.Empty();
    // 重新填充新数据
    SaveComboBox->AddOption(NewGameOption);
    OptionToSlot.Add(NewGameOption, -1);
    //获得所有存档名，并添加进入下拉框
    UBattleBlasterGameInstance* GI = GetGameInstance<UBattleBlasterGameInstance>();
    if (GI)
    {
        TArray<FString> SaveNames = GI->GetAllSaveSlots();
        for (int32 i = 0; i < SaveNames.Num(); i++)
        {
            SaveComboBox->AddOption(SaveNames[i]);
            // 将 UI 上显示的名字，映射到对应的数组索引 (i)
            OptionToSlot.Add(SaveNames[i], i);
        }
    }

    SaveComboBox->SetSelectedOption(NewGameOption); // 默认选中"新游戏"
}

//当玩家在下拉菜单里选择了一个存档后，去读取那个存档的具体数据，
// 并把摘要信息（关卡、地图大小）显示在旁边的文本控件上；如果没选或者选的是新建游戏，就提示“开始新游戏”
void UMainMenuWidget::OnSaveSelected(FString SelectedItem, ESelectInfo::Type SelectionType)
{
    //如果文本框为空
    if (!SaveInfoText) return;

   int32* Value = OptionToSlot.Find(SelectedItem);
    UBattleBlasterGameInstance* GI = GetGameInstance<UBattleBlasterGameInstance>();

    if (Value && GI)
    {
        GI->SelectSave = *Value;
        GI->ChangeVictoryNum();
    }
    FString InfoStr = FString::Printf(TEXT("当前选中：%s"), *SelectedItem);
    SaveInfoText->SetText(FText::FromString(InfoStr));
}

void UMainMenuWidget::OnDeleteClicked()
{
    if (!SaveComboBox) return;

    const FString Selected = SaveComboBox->GetSelectedOption();

    // "新游戏"不是存档，不能删除
    if (Selected.Equals(NewGameOption))return;
    int32* Key = OptionToSlot.Find(Selected);
    if (!Key) return;

    UBattleBlasterGameInstance* GI = GetGameInstance<UBattleBlasterGameInstance>();
    if (!GI) return;

    int32 KeyCopy = *Key;   // 先复制一份，因为下面会从 Map 中移除这一项，原指针会失效
    GI->DeleteSave(KeyCopy);
    // 更新界面
    RefreshSaveList();
   
}
