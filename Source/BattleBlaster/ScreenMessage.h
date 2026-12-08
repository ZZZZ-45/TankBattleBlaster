// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "ScreenMessage.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API UScreenMessage : public UUserWidget
{
	GENERATED_BODY()
	
public:
	//必须与控件蓝图中对应组件名一致！！！MessageTextBlock鼠标准心,meta = (BindWidget)直接绑定到了对应控件上！。
	UPROPERTY(EditAnywhere,meta = (BindWidget))
	UTextBlock* MessageTextBlock;
	//生命进度条。
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UProgressBar* HealthBar;
	//弹丸数量进度条
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UProgressBar* ProjectileNumberBar;

	//设置打印展示的文本
	void SetMessageText(FString Message);
	//设置生命进度条的填充
	void SetPlayerHealthBarPercent(float NewPercent);
	//增加生命进度条长度
	//设置弹丸数量进度条的填充
	void SetPlayerProjectileNumberBar(float NewPercent);

};
