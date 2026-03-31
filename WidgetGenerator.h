// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WidgetConfigParser.h"
#include "WidgetFactory.h"
#include "WidgetGenerator.generated.h"

/**
 * 主控件生成器，整合JSON解析和控件工厂
 */
UCLASS(Blueprintable)
class CLAW_API UWidgetGenerator : public UObject
{
	GENERATED_BODY()

public:
	UWidgetGenerator();

	/**
	 * 初始化控件生成器（注册所有工厂类型）
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	void Initialize();

	/**
	 * 从配置文件生成完整UI结构
	 * @param ConfigFilePath 配置文件路径
	 * @param OutUIConfig 输出的UI配置
	 * @return 是否成功加载配置
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	bool LoadUIConfigFromFile(const FString& ConfigFilePath, FUIConfig& OutUIConfig);

	/**
	 * 生成Tab控件（包含标题和所有行）
	 * @param TabConfig Tab配置
	 * @return 生成的Tab控件，失败返回nullptr
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	TSharedPtr<SWidget> GenerateTab(const FTabConfig& TabConfig);

	/**
	 * 生成行控件（包含标题和所有控件）
	 * @param LineConfig 行配置
	 * @return 生成的行控件，失败返回nullptr
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	TSharedPtr<SWidget> GenerateLine(const FLineConfig& LineConfig);

	/**
	 * 从配置文件生成控件（扁平化，向后兼容）
	 * @param ConfigFilePath 配置文件路径
	 * @param OutWidgets 生成的控件列表
	 * @return 是否成功生成
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	bool GenerateWidgetsFromConfig(const FString& ConfigFilePath, TArray<TSharedPtr<SWidget>>& OutWidgets);

	/**
	 * 从配置文件生成控件并添加到指定容器（扁平化，向后兼容）
	 * @param ConfigFilePath 配置文件路径
	 * @param ContainerWidget 容器控件
	 * @return 是否成功生成并添加
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	bool GenerateAndAddToContainer(const FString& ConfigFilePath, TSharedPtr<SVerticalBox> ContainerWidget);

	/**
	 * 生成单个控件
	 * @param WidgetConfig 控件配置
	 * @return 生成的控件，失败返回nullptr
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	TSharedPtr<SWidget> GenerateSingleWidget(const FWidgetConfig& WidgetConfig);

	/**
	 * 获取已加载的UI配置
	 * @return UI配置
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	FUIConfig GetLoadedUIConfig() const { return LoadedUIConfig; }

	/**
	 * 获取已加载的控件配置（扁平化，向后兼容）
	 * @return 控件配置列表
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	TArray<FWidgetConfig> GetLoadedWidgetConfigs() const { return LoadedWidgetConfigs; }

	/**
	 * 获取已生成的控件
	 * @return 生成的控件列表
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	TArray<TSharedPtr<SWidget>> GetGeneratedWidgets() const { return GeneratedWidgets; }

	/**
	 * 清空生成的控件
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	void ClearGeneratedWidgets();

private:
	// 已加载的完整UI配置
	UPROPERTY()
	FUIConfig LoadedUIConfig;

	// 已加载的控件配置（扁平化，向后兼容）
	UPROPERTY()
	TArray<FWidgetConfig> LoadedWidgetConfigs;

	// 已生成的控件
	TArray<TSharedPtr<SWidget>> GeneratedWidgets;

	// JSON解析器
	UPROPERTY()
	UWidgetConfigParser* ConfigParser;

	// 控件工厂
	UPROPERTY()
	UWidgetFactory* WidgetFactory;
};