// Fill out your copyright notice in the Description page of Project Settings.

#include "LineBreakWidgetFactory.h"
#include "SlateBasics.h"

ULineBreakWidgetFactory::ULineBreakWidgetFactory()
{
	// 注册LineBreak类型到工厂
	RegisterWidgetType(TEXT("LineBreak"), StaticClass());
}

TSharedPtr<SWidget> ULineBreakWidgetFactory::CreateWidgetImpl(
	const FString& Title,
	const TMap<FString, FString>& AdditionalParams
)
{
	// 获取高度参数（默认为10像素）
	float Height = 10.0f;
	if (const FString* HeightPtr = AdditionalParams.Find(TEXT("Height")))
	{
		Height = FCString::Atof(**HeightPtr);
	}

	// 创建换行/分隔符控件（实际上是一个固定高度的空白控件）
	// 也可以创建分隔线
	TSharedPtr<SSpacer> LineBreak = SNew(SSpacer)
		.Size(FVector2D(0.0f, Height));

	// 或者创建分隔线（注释掉上面的，使用下面的代码创建分隔线）
	/*
	TSharedPtr<SBorder> Separator = SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
		.BorderBackgroundColor(FLinearColor(0.5f, 0.5f, 0.5f, 0.3f))
		.Padding(FMargin(0.0f, Height / 2.0f, 0.0f, Height / 2.0f))
		[
			SNew(SBox)
				.HeightOverride(1.0f)
		];
	
	return Separator;
	*/

	return LineBreak;
}