// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WidgetExampleUsage.generated.h"

/**
 * 示例类，展示如何使用控件生成器
 */
UCLASS()
class CLAW_API AWidgetExampleUsage : public AActor
{
	GENERATED_BODY()
	
public:	
	AWidgetExampleUsage();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	/**
	 * 创建UI并显示
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	void CreateAndShowWidgets();

	/**
	 * 从指定配置文件创建控件
	 * @param ConfigFilePath 配置文件路径
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	void CreateWidgetsFromFile(const FString& ConfigFilePath);

private:
	// 控件生成器
	UPROPERTY()
	class UWidgetGenerator* WidgetGenerator;

	// 创建的控件引用
	TArray<TSharedPtr<class SWidget>> CreatedWidgets;

	// 示例：创建一个简单的窗口来显示生成的控件
	void CreateExampleWindow();
};