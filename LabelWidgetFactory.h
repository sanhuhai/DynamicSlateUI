// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetFactory.h"
#include "LabelWidgetFactory.generated.h"

/**
 * Label控件工厂
 */
UCLASS()
class CLAW_API ULabelWidgetFactory : public UWidgetFactory
{
	GENERATED_BODY()

public:
	ULabelWidgetFactory();

protected:
	/**
	 * 创建Label控件
	 * @param Title 标签文本
	 * @param AdditionalParams 额外参数
	 * @return 创建的Label控件
	 */
	virtual TSharedPtr<SWidget> CreateWidgetImpl(
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	) override;
};