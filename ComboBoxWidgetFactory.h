// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetFactory.h"
#include "ComboBoxWidgetFactory.generated.h"

/**
 * ComboBox控件工厂
 */
UCLASS()
class CLAW_API UComboBoxWidgetFactory : public UWidgetFactory
{
	GENERATED_BODY()

public:
	UComboBoxWidgetFactory();

protected:
	/**
	 * 创建ComboBox控件
	 * @param Title 组合框标题/提示文本
	 * @param AdditionalParams 额外参数（包含Options数据源等）
	 * @return 创建的ComboBox控件
	 */
	virtual TSharedPtr<SWidget> CreateWidgetImpl(
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	) override;

private:
	/**
	 * 获取选项列表
	 * @param OptionsSource 选项数据源标识
	 * @return 选项列表
	 */
	TArray<TSharedPtr<FString>> GetOptions(const FString& OptionsSource);

	/**
	 * 处理选项选择变化
	 */
	void HandleSelectionChanged(TSharedPtr<FString> NewSelection, ESelectInfo::Type SelectInfo, const FString& CallbackName);
};