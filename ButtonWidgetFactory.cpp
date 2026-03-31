// Fill out your copyright notice in the Description page of Project Settings.

#include "ButtonWidgetFactory.h"
#include "SlateBasics.h"
#include "Widgets/Input/SButton.h"
#include "Engine/Engine.h"

UButtonWidgetFactory::UButtonWidgetFactory()
{
	// 注册Button类型到工厂
	RegisterWidgetType(TEXT("Button"), StaticClass());
}

TSharedPtr<SWidget> UButtonWidgetFactory::CreateWidgetImpl(
	const FString& Title,
	const TMap<FString, FString>& AdditionalParams
)
{
	// 从额外参数中获取回调函数名
	FString CallbackName;
	if (const FString* CallbackPtr = AdditionalParams.Find(TEXT("OnClick")))
	{
		CallbackName = *CallbackPtr;
	}

	// 创建Button控件
	TSharedPtr<SButton> Button = SNew(SButton)
		.Text(FText::FromString(Title))
		.OnClicked_Lambda([this, CallbackName]() 
		{
			return HandleButtonClicked(CallbackName);
		});

	return Button;
}

FReply UButtonWidgetFactory::HandleButtonClicked(const FString& CallbackName)
{
	if (!CallbackName.IsEmpty())
	{
		// 这里应该调用对应的回调函数
		// 在实际项目中，可以通过反射调用UObject的方法
		UE_LOG(LogTemp, Log, TEXT("Button clicked, callback: %s"), *CallbackName);
		
		// 示例：广播事件或调用委托
		// 在实际实现中，这里应该触发对应的游戏逻辑
	}
	
	return FReply::Handled();
}