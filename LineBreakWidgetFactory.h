// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetFactory.h"
#include "LineBreakWidgetFactory.generated.h"

/**
 * LineBreak控件工厂（用于创建换行/分隔符）
 */
UCLASS()
class CLAW_API ULineBreakWidgetFactory : public UWidgetFactory
{
	GENERATED_BODY()

public:
	ULineBreakWidgetFactory();

protected:
	/**
	 * 创建LineBreak控件（实际上是一个空白或分隔符控件）
	 * @param Title 未使用（为了接口一致性）
	 * @param AdditionalParams 额外参数（可以指定高度等）
	 * @return 创建的LineBreak控件
	 */
	virtual TSharedPtr<SWidget> CreateWidgetImpl(
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	) override;
};