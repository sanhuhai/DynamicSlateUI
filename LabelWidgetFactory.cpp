// Fill out your copyright notice in the Description page of Project Settings.

#include "LabelWidgetFactory.h"
#include "SlateBasics.h"
#include "Widgets/Text/STextBlock.h"

ULabelWidgetFactory::ULabelWidgetFactory()
{
	// 注册Label类型到工厂
	RegisterWidgetType(TEXT("Label"), StaticClass());
}

TSharedPtr<SWidget> ULabelWidgetFactory::CreateWidgetImpl(
	const FString& Title,
	const TMap<FString, FString>& AdditionalParams
)
{
	// 创建简单的文本标签
	TSharedPtr<STextBlock> Label = SNew(STextBlock)
		.Text(FText::FromString(Title))
		.AutoWrapText(true);

	// 可以根据需要添加更多样式
	return Label;
}