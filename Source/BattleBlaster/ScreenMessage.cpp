// Fill out your copyright notice in the Description page of Project Settings.


#include "ScreenMessage.h"

void UScreenMessage::SetMessageText(FString Message)
{
	FText Text = FText::FromString(Message);
	MessageTextBlock->SetText(Text);

}

void UScreenMessage::SetPlayerHealthBarPercent(float NewPercent)
{
	if (NewPercent >= 0.0f && NewPercent <= 1.0f)
	{
		//直接设置百分比
		HealthBar->SetPercent(NewPercent);
	}
	
}

void UScreenMessage::SetPlayerProjectileNumberBar(float NewPercent)
{
	if (NewPercent >= 0.0f && NewPercent <= 1.0f)
	{
		//直接设置百分比
		ProjectileNumberBar->SetPercent(NewPercent);
	}
}
