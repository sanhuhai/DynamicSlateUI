// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetFactory.h"
#include "ButtonWidgetFactory.generated.h"

/**
 * Button控件工厂
 */
UCLASS()
class CLAW_API UButtonWidgetFactory : public UWidgetFactory
{
	GENERATED_BODY()

public:
	UButtonWidgetFactory();

protected:
	/**
	 * 创建Button控件
	 * @param Title 按钮文本
	 * @param AdditionalParams 额外参数（包含OnClick回调函数名）
	 * @return 创建的Button控件
	 */
	virtual TSharedPtr<SWidget> CreateWidgetImpl(
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	) override;

private:
	/**
	 * 处理按钮点击事件
	 */
	FReply HandleButtonClicked(const FString& CallbackName);
};