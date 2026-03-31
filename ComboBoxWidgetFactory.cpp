// Fill out your copyright notice in the Description page of Project Settings.

#include "ComboBoxWidgetFactory.h"
#include "SlateBasics.h"
#include "Widgets/Input/SComboBox.h"
#include "Engine/Engine.h"

UComboBoxWidgetFactory::UComboBoxWidgetFactory()
{
	// 注册ComboBox类型到工厂（支持两种大小写）
	RegisterWidgetType(TEXT("ComboBox"), StaticClass());
	RegisterWidgetType(TEXT("Combobox"), StaticClass());
}

TSharedPtr<SWidget> UComboBoxWidgetFactory::CreateWidgetImpl(
	const FString& Title,
	const TMap<FString, FString>& AdditionalParams
)
{
	// 获取选项数据源
	FString OptionsSource;
	if (const FString* OptionsPtr = AdditionalParams.Find(TEXT("Options")))
	{
		OptionsSource = *OptionsPtr;
	}

	// 获取是否可搜索
	bool bSearchable = false;
	if (const FString* SearchablePtr = AdditionalParams.Find(TEXT("Searchable")))
	{
		bSearchable = (*SearchablePtr).Equals(TEXT("true"), ESearchCase::IgnoreCase);
	}

	// 获取回调函数名
	FString CallbackName;
	if (const FString* CallbackPtr = AdditionalParams.Find(TEXT("OnSelectionChanged")))
	{
		CallbackName = *CallbackPtr;
	}

	// 获取选项列表
	TArray<TSharedPtr<FString>> Options = GetOptions(OptionsSource);

	// 创建ComboBox
	TSharedPtr<SComboBox<TSharedPtr<FString>>> ComboBox = SNew(SComboBox<TSharedPtr<FString>>)
		.OptionsSource(&Options)
		.OnSelectionChanged_Lambda([this, CallbackName](TSharedPtr<FString> NewSelection, ESelectInfo::Type SelectInfo)
		{
			HandleSelectionChanged(NewSelection, SelectInfo, CallbackName);
		})
		.OnGenerateWidget_Lambda([](TSharedPtr<FString> Item)
		{
			return SNew(STextBlock)
				.Text(FText::FromString(*Item))
				.Margin(FMargin(2.0f));
		})
		.Content()
		[
			SNew(STextBlock)
				.Text(FText::FromString(Title))
		];

	// 如果可搜索，可以添加搜索框（简化版）
	// 在实际实现中，可能需要创建更复杂的带搜索功能的ComboBox

	return ComboBox;
}

TArray<TSharedPtr<FString>> UComboBoxWidgetFactory::GetOptions(const FString& OptionsSource)
{
	TArray<TSharedPtr<FString>> Options;

	if (!OptionsSource.IsEmpty())
	{
		// 这里应该根据OptionsSource获取实际数据
		// 示例：模拟一些选项
		Options.Add(MakeShareable(new FString(TEXT("Option 1"))));
		Options.Add(MakeShareable(new FString(TEXT("Option 2"))));
		Options.Add(MakeShareable(new FString(TEXT("Option 3"))));
		Options.Add(MakeShareable(new FString(TEXT("Option 4"))));
	}
	else
	{
		// 默认选项
		Options.Add(MakeShareable(new FString(TEXT("Select an option"))));
	}

	return Options;
}

void UComboBoxWidgetFactory::HandleSelectionChanged(
	TSharedPtr<FString> NewSelection, 
	ESelectInfo::Type SelectInfo,
	const FString& CallbackName
)
{
	if (NewSelection.IsValid())
	{
		UE_LOG(LogTemp, Log, TEXT("ComboBox selection changed to: %s"), **NewSelection);
		
		if (!CallbackName.IsEmpty())
		{
			// 调用对应的回调函数
			UE_LOG(LogTemp, Log, TEXT("Callback: %s"), *CallbackName);
		}
	}
}