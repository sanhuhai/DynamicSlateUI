// Fill out your copyright notice in the Description page of Project Settings.

#include "WidgetFactory.h"
#include "SlateBasics.h"
#include "Engine/Engine.h"

// 初始化静态成员变量
TMap<FString, TSubclassOf<UWidgetFactory>> UWidgetFactory::WidgetTypeMap;

UWidgetFactory::UWidgetFactory()
{
	// 构造函数
}

TSharedPtr<SWidget> UWidgetFactory::CreateWidget(
	const FString& WidgetType, 
	const FString& Title,
	const TMap<FString, FString>& AdditionalParams
)
{
	// 通过反射查找对应的工厂类
	UWidgetFactory* Factory = FindFactoryByType(WidgetType);
	if (!Factory)
	{
		UE_LOG(LogTemp, Error, TEXT("Widget type '%s' not registered in factory"), *WidgetType);
		return nullptr;
	}

	// 调用工厂创建控件
	return Factory->CreateWidgetImpl(Title, AdditionalParams);
}

void UWidgetFactory::RegisterWidgetType(const FString& TypeName, TSubclassOf<UWidgetFactory> FactoryClass)
{
	if (FactoryClass)
	{
		WidgetTypeMap.Add(TypeName, FactoryClass);
		UE_LOG(LogTemp, Log, TEXT("Registered widget type: %s with factory class: %s"), 
			*TypeName, *FactoryClass->GetName());
	}
}

TArray<FString> UWidgetFactory::GetRegisteredWidgetTypes()
{
	TArray<FString> Types;
	WidgetTypeMap.GetKeys(Types);
	return Types;
}

UWidgetFactory* UWidgetFactory::FindFactoryByType(const FString& WidgetType)
{
	if (TSubclassOf<UWidgetFactory>* FactoryClassPtr = WidgetTypeMap.Find(WidgetType))
	{
		UClass* FactoryClass = *FactoryClassPtr;
		if (FactoryClass)
		{
			return NewObject<UWidgetFactory>(GEngine->GetWorld(), FactoryClass);
		}
	}
	
	return nullptr;
}