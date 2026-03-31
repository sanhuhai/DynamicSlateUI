// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Dom/JsonObject.h"
#include "WidgetConfigParser.generated.h"

/**
 * 控件配置结构体
 */
USTRUCT(BlueprintType)
struct FWidgetConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	FString Id;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	FString Type;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	FString Title;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	bool bSearchable;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	FString Options;

	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	FString OnClick;

	// 其他可能的参数
	UPROPERTY(BlueprintReadWrite, Category = "Widget")
	TMap<FString, FString> AdditionalParams;

	FWidgetConfig()
		: bSearchable(false)
	{
	}
};

/**
 * 行配置结构体（包含多个控件）
 */
USTRUCT(BlueprintType)
struct FLineConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	FString Title;

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TArray<FWidgetConfig> Widgets;

	// 行的额外参数
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TMap<FString, FString> AdditionalParams;

	FLineConfig()
	{
	}
};

/**
 * Tab配置结构体（包含多个行）
 */
USTRUCT(BlueprintType)
struct FTabConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	FString Title;

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	int32 Order;

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	FString StringTable;

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TArray<FLineConfig> Lines;

	// Tab的额外参数
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TMap<FString, FString> AdditionalParams;

	FTabConfig()
		: Order(0)
	{
	}
};

/**
 * 完整UI配置结构体（包含多个Tab）
 */
USTRUCT(BlueprintType)
struct FUIConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TArray<FTabConfig> Tabs;

	// 全局配置参数
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TMap<FString, FString> GlobalParams;

	FUIConfig()
	{
	}
};

/**
 * JSON配置文件解析器
 */
UCLASS(Blueprintable)
class CLAW_API UWidgetConfigParser : public UObject
{
	GENERATED_BODY()

public:
	UWidgetConfigParser();

	/**
	 * 从JSON文件加载完整UI配置
	 * @param FilePath JSON文件路径
	 * @param OutUIConfig 输出的UI配置
	 * @return 是否成功加载
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	bool LoadUIConfigFromFile(const FString& FilePath, FUIConfig& OutUIConfig);

	/**
	 * 从JSON字符串加载完整UI配置
	 * @param JsonString JSON字符串
	 * @param OutUIConfig 输出的UI配置
	 * @return 是否成功加载
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	bool LoadUIConfigFromString(const FString& JsonString, FUIConfig& OutUIConfig);

	/**
	 * 从JSON文件加载所有控件配置（扁平化，向后兼容）
	 * @param FilePath JSON文件路径
	 * @param OutWidgetConfigs 输出的控件配置列表
	 * @return 是否成功加载
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	bool LoadWidgetConfigsFromFile(const FString& FilePath, TArray<FWidgetConfig>& OutWidgetConfigs);

	/**
	 * 从JSON字符串加载所有控件配置（扁平化，向后兼容）
	 * @param JsonString JSON字符串
	 * @param OutWidgetConfigs 输出的控件配置列表
	 * @return 是否成功加载
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	bool LoadWidgetConfigsFromString(const FString& JsonString, TArray<FWidgetConfig>& OutWidgetConfigs);

	/**
	 * 获取默认配置文件路径
	 * @return 默认配置文件路径
	 */
	UFUNCTION(BlueprintCallable, Category = "Widget")
	static FString GetDefaultConfigPath();

private:
	/**
	 * 解析JSON对象为Tab配置
	 * @param JsonObject JSON对象
	 * @param OutTabConfig 输出的Tab配置
	 * @return 是否成功解析
	 */
	bool ParseTabConfig(const TSharedPtr<FJsonObject>& JsonObject, FTabConfig& OutTabConfig);

	/**
	 * 解析JSON对象为行配置
	 * @param JsonObject JSON对象
	 * @param OutLineConfig 输出的行配置
	 * @return 是否成功解析
	 */
	bool ParseLineConfig(const TSharedPtr<FJsonObject>& JsonObject, FLineConfig& OutLineConfig);

	/**
	 * 解析JSON对象为控件配置
	 * @param JsonObject JSON对象
	 * @param OutConfig 输出的控件配置
	 * @return 是否成功解析
	 */
	bool ParseWidgetConfig(const TSharedPtr<FJsonObject>& JsonObject, FWidgetConfig& OutConfig);
};