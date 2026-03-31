// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WidgetFactory.generated.h"

class SWidget;

/**
 * 控件工厂基类，使用反射机制动态创建Slate控件
 */
UCLASS(Abstract, Blueprintable)
class CLAW_API UWidgetFactory : public UObject
{
	GENERATED_BODY()

public:
	UWidgetFactory();
	
	/**
	 * 根据控件类型名称创建对应的控件实例
	 * @param WidgetType 控件类型名称（如"Button", "Label", "ComboBox"等）
	 * @param Title 控件标题/显示文本
	 * @param AdditionalParams 额外的参数（JSON格式）
	 * @return 创建的Slate控件指针，失败返回nullptr
	 */
	virtual TSharedPtr<SWidget> CreateWidget(
		const FString& WidgetType, 
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	);

	/**
	 * 注册控件类型到工厂
	 * @param TypeName 控件类型名称
	 * @param FactoryClass 对应的工厂类
	 */
	static void RegisterWidgetType(const FString& TypeName, TSubclassOf<UWidgetFactory> FactoryClass);

	/**
	 * 获取已注册的控件类型列表
	 * @return 所有已注册的控件类型名称
	 */
	static TArray<FString> GetRegisteredWidgetTypes();

	/**
	 * 通过反射查找并创建控件工厂实例
	 * @param WidgetType 控件类型名称
	 * @return 控件工厂实例，失败返回nullptr
	 */
	static UWidgetFactory* FindFactoryByType(const FString& WidgetType);

protected:
	/**
	 * 创建具体控件的虚函数，由子类实现
	 * @param Title 控件标题
	 * @param AdditionalParams 额外参数
	 * @return 创建的Slate控件
	 */
	virtual TSharedPtr<SWidget> CreateWidgetImpl(
		const FString& Title,
		const TMap<FString, FString>& AdditionalParams
	) PURE_VIRTUAL(UWidgetFactory::CreateWidgetImpl, return nullptr;);

private:
	// 静态映射：控件类型名称 -> 工厂类
	static TMap<FString, TSubclassOf<UWidgetFactory>> WidgetTypeMap;
};