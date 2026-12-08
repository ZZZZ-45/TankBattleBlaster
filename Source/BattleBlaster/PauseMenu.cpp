// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Tank.h"
#include "Engine/AssetManager.h"      // 必须！提供 UAssetManager 和 FPrimaryAssetId
#include "Engine/StreamableManager.h" // 如果你要做异步加载(LoadAssetAsync)需要，同步加载可暂不包含
#include "MapPrimaryDataAsset.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PlayerTankSaveGame.h"
#include "BattleBlasterGameInstance.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

    if (ContinuePlayButton)
    {
        ContinuePlayButton->OnClicked.AddDynamic(this, &UPauseMenu::OnContinuePlayClicked);
    }
    if (ReturnMainMenuButton)
    {
        ReturnMainMenuButton->OnClicked.AddDynamic(this, &UPauseMenu::OnReturnMainMenuClicked);
    }
    if (RecordButton)
    {
        RecordButton->OnClicked.AddDynamic(this, &UPauseMenu::OnRecordClicked);
    }
    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UPauseMenu::OnRQuitClicked);
    }
    
}

void UPauseMenu::OnContinuePlayClicked()
{
    //结束控件显示
    Cast<ATank>(UGameplayStatics::GetPlayerPawn(this,0))->TogglePauseMenu();
}

void UPauseMenu::OnReturnMainMenuClicked()
{
    UGameplayStatics::OpenLevel(this, GameLevelName);
}

void UPauseMenu::OnRecordClicked()
{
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
    APawn* Player = UGameplayStatics::GetPlayerPawn(this,0);
    FString SlotName = FString::Printf(TEXT("PlayerSlot"));
    // 1. 先读旧的（如果存在）
    UPlayerTankSaveGame* SaveGameInstance = Cast<UPlayerTankSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));

    // 2. 如果不存在，才创建新的
    if (!SaveGameInstance)
    {
        SaveGameInstance = Cast<UPlayerTankSaveGame>(UGameplayStatics::CreateSaveGameObject(UPlayerTankSaveGame::StaticClass()));
    }
    if (Player && SaveGameInstance)
    {
        ATank* PlayerTank = Cast<ATank>(Player);
        UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld());
        if (!GameInstance)
        {
            return;
        }
        UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
        if (!BattleBlasterGameInstance)
        {
            return;
        }
        if (PlayerTank)
        {//获得时间
            FDateTime Time = FDateTime::Now();
            SaveGameInstance->PlayerPlayGameSaveTArray.Add(FPlayerPlayGameSaveDataStruct(BattleBlasterGameInstance->CurrentVictoryNum,
                PlayerTank->HealthComp->MaxHealth,
                PlayerTank->HealthComp->CurrentHealth,
                PlayerTank->MaxProjectileNum,
                Time));
            // 3. 保存到本地硬盘（指定一个槽位名字，比如 "PlayerSlot1"）
            UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, 0);

            RecordMessageTextBlock->SetText(FText::FromString(TEXT("存档成功！")));
        }
        else
        {
            RecordMessageTextBlock->SetText(FText::FromString(TEXT("存档失败！")));
        }
        FTimerHandle TimerHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UPauseMenu::SetNullText, 2.0f, false);
    }
}

void UPauseMenu::OnRQuitClicked()
{
    //请求退出当前游戏关闭整个应用程序。
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UPauseMenu::SetNullText()
{
    RecordMessageTextBlock->SetText(FText::FromString(TEXT("")));
}
