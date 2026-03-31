// Fill out your copyright notice in the Description page of Project Settings.

#include "WidgetConfigParser.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/Paths.h"

UWidgetConfigParser::UWidgetConfigParser()
{
	// 构造函数
}

bool UWidgetConfigParser::LoadUIConfigFromFile(const FString& FilePath, FUIConfig& OutUIConfig)
{
	// 读取文件内容
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load UI config file: %s"), *FilePath);
		return false;
	}

	return LoadUIConfigFromString(JsonString, OutUIConfig);
}

bool UWidgetConfigParser::LoadUIConfigFromString(const FString& JsonString, FUIConfig& OutUIConfig)
{
	// 清空输出配置
	OutUIConfig = FUIConfig();

	// 解析JSON
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(JsonString);

	if (!FJsonSerializer::Deserialize(JsonReader, JsonObject) || !JsonObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse UI config JSON"));
		return false;
	}

	// 获取Tabs数组
	const TArray<TSharedPtr<FJsonValue>>* TabsArray;
	if (JsonObject->TryGetArrayField(TEXT("Tabs"), TabsArray))
	{
		// 解析所有Tab配置
		for (const TSharedPtr<FJsonValue>& TabValue : *TabsArray)
		{
			const TSharedPtr<FJsonObject> TabObject = TabValue->AsObject();
			if (TabObject.IsValid())
			{
				FTabConfig TabConfig;
				if (ParseTabConfig(TabObject, TabConfig))
				{
					OutUIConfig.Tabs.Add(TabConfig);
				}
			}
		}
	}
	else
	{
		// 向后兼容：直接解析Widgets数组（旧格式）
		const TArray<TSharedPtr<FJsonValue>>* WidgetsArray;
		if (JsonObject->TryGetArrayField(TEXT("Widgets"), WidgetsArray))
		{
			// 创建一个默认的Tab和Line来容纳所有控件
			FTabConfig DefaultTab;
			DefaultTab.Title = TEXT("Default Tab");
			DefaultTab.Order = 0;
			
			FLineConfig DefaultLine;
			DefaultLine.Title = TEXT("Default Line");
			
			// 解析所有控件
			for (const TSharedPtr<FJsonValue>& WidgetValue : *WidgetsArray)
			{
				const TSharedPtr<FJsonObject> WidgetObject = WidgetValue->AsObject();
				if (WidgetObject.IsValid())
				{
					FWidgetConfig WidgetConfig;
					if (ParseWidgetConfig(WidgetObject, WidgetConfig))
					{
						DefaultLine.Widgets.Add(WidgetConfig);
					}
				}
			}
			
			DefaultTab.Lines.Add(DefaultLine);
			OutUIConfig.Tabs.Add(DefaultTab);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("JSON config missing both 'Tabs' and 'Widgets' arrays"));
			return false;
		}
	}

	// 解析全局参数
	const TSharedPtr<FJsonObject>* GlobalParamsObject;
	if (JsonObject->TryGetObjectField(TEXT("GlobalParams"), GlobalParamsObject))
	{
		for (const auto& Param : (*GlobalParamsObject)->Values)
		{
			FString Value;
			if (Param.Value->TryGetString(Value))
			{
				OutUIConfig.GlobalParams.Add(Param.Key, Value);
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Successfully loaded UI config with %d tabs"), OutUIConfig.Tabs.Num());
	return OutUIConfig.Tabs.Num() > 0;
}

bool UWidgetConfigParser::LoadWidgetConfigsFromFile(const FString& FilePath, TArray<FWidgetConfig>& OutWidgetConfigs)
{
	// 使用新的方法加载完整配置，然后扁平化所有控件
	FUIConfig UIConfig;
	if (!LoadUIConfigFromFile(FilePath, UIConfig))
	{
		return false;
	}

	// 扁平化所有控件
	OutWidgetConfigs.Empty();
	for (const FTabConfig& Tab : UIConfig.Tabs)
	{
		for (const FLineConfig& Line : Tab.Lines)
		{
			OutWidgetConfigs.Append(Line.Widgets);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded %d flattened widget configurations"), OutWidgetConfigs.Num());
	return true;
}

bool UWidgetConfigParser::LoadWidgetConfigsFromString(const FString& JsonString, TArray<FWidgetConfig>& OutWidgetConfigs)
{
	// 使用新的方法加载完整配置，然后扁平化所有控件
	FUIConfig UIConfig;
	if (!LoadUIConfigFromString(JsonString, UIConfig))
	{
		return false;
	}

	// 扁平化所有控件
	OutWidgetConfigs.Empty();
	for (const FTabConfig& Tab : UIConfig.Tabs)
	{
		for (const FLineConfig& Line : Tab.Lines)
		{
			OutWidgetConfigs.Append(Line.Widgets);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded %d flattened widget configurations"), OutWidgetConfigs.Num());
	return true;
}

FString UWidgetConfigParser::GetDefaultConfigPath()
{
	// 返回默认配置文件路径
	return FPaths::ProjectContentDir() / TEXT("Config/WidgetType.json");
}

bool UWidgetConfigParser::ParseTabConfig(const TSharedPtr<FJsonObject>& JsonObject, FTabConfig& OutTabConfig)
{
	// 解析基本字段
	JsonObject->TryGetStringField(TEXT("Title"), OutTabConfig.Title);
	JsonObject->TryGetNumberField(TEXT("Order"), OutTabConfig.Order);
	JsonObject->TryGetStringField(TEXT("StringTable"), OutTabConfig.StringTable);

	// 解析Lines数组
	const TArray<TSharedPtr<FJsonValue>>* LinesArray;
	if (JsonObject->TryGetArrayField(TEXT("Lines"), LinesArray))
	{
		for (const TSharedPtr<FJsonValue>& LineValue : *LinesArray)
		{
			const TSharedPtr<FJsonObject> LineObject = LineValue->AsObject();
			if (LineObject.IsValid())
			{
				FLineConfig LineConfig;
				if (ParseLineConfig(LineObject, LineConfig))
				{
					OutTabConfig.Lines.Add(LineConfig);
				}
			}
		}
	}

	// 解析其他字段到AdditionalParams
	for (const auto& Field : JsonObject->Values)
	{
		FString FieldName = Field.Key;
		if (FieldName != TEXT("Title") && FieldName != TEXT("Order") && 
			FieldName != TEXT("StringTable") && FieldName != TEXT("Lines"))
		{
			FString FieldValue;
			if (Field.Value->TryGetString(FieldValue))
			{
				OutTabConfig.AdditionalParams.Add(FieldName, FieldValue);
			}
		}
	}

	// 验证必要字段
	if (OutTabConfig.Title.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Tab config missing 'Title' field"));
		return false;
	}

	return true;
}

bool UWidgetConfigParser::ParseLineConfig(const TSharedPtr<FJsonObject>& JsonObject, FLineConfig& OutLineConfig)
{
	// 解析基本字段
	JsonObject->TryGetStringField(TEXT("Title"), OutLineConfig.Title);

	// 解析Widgets数组
	const TArray<TSharedPtr<FJsonValue>>* WidgetsArray;
	if (JsonObject->TryGetArrayField(TEXT("Widgets"), WidgetsArray))
	{
		for (const TSharedPtr<FJsonValue>& WidgetValue : *WidgetsArray)
		{
			const TSharedPtr<FJsonObject> WidgetObject = WidgetValue->AsObject();
			if (WidgetObject.IsValid())
			{
				FWidgetConfig WidgetConfig;
				if (ParseWidgetConfig(WidgetObject, WidgetConfig))
				{
					OutLineConfig.Widgets.Add(WidgetConfig);
				}
			}
		}
	}

	// 解析其他字段到AdditionalParams
	for (const auto& Field : JsonObject->Values)
	{
		FString FieldName = Field.Key;
		if (FieldName != TEXT("Title") && FieldName != TEXT("Widgets"))
		{
			FString FieldValue;
			if (Field.Value->TryGetString(FieldValue))
			{
				OutLineConfig.AdditionalParams.Add(FieldName, FieldValue);
			}
		}
	}

	return true;
}

bool UWidgetConfigParser::ParseWidgetConfig(const TSharedPtr<FJsonObject>& JsonObject, FWidgetConfig& OutConfig)
{
	// 解析基本字段
	JsonObject->TryGetStringField(TEXT("Id"), OutConfig.Id);
	JsonObject->TryGetStringField(TEXT("Type"), OutConfig.Type);
	JsonObject->TryGetStringField(TEXT("Title"), OutConfig.Title);
	JsonObject->TryGetStringField(TEXT("Options"), OutConfig.Options);
	JsonObject->TryGetStringField(TEXT("OnClick"), OutConfig.OnClick);

	// 解析布尔值字段
	bool bSearchable = false;
	if (JsonObject->TryGetBoolField(TEXT("Searchable"), bSearchable))
	{
		OutConfig.bSearchable = bSearchable;
	}
	else
	{
		// 尝试从字符串解析
		FString SearchableStr;
		if (JsonObject->TryGetStringField(TEXT("Searchable"), SearchableStr))
		{
			OutConfig.bSearchable = SearchableStr.Equals(TEXT("true"), ESearchCase::IgnoreCase);
		}
	}

	// 将常用字段添加到AdditionalParams
	if (!OutConfig.Id.IsEmpty())
	{
		OutConfig.AdditionalParams.Add(TEXT("Id"), OutConfig.Id);
	}
	if (!OutConfig.Options.IsEmpty())
	{
		OutConfig.AdditionalParams.Add(TEXT("Options"), OutConfig.Options);
	}
	if (!OutConfig.OnClick.IsEmpty())
	{
		OutConfig.AdditionalParams.Add(TEXT("OnClick"), OutConfig.OnClick);
	}
	OutConfig.AdditionalParams.Add(TEXT("Searchable"), OutConfig.bSearchable ? TEXT("true") : TEXT("false"));

	// 解析其他可能的字段到AdditionalParams
	for (const auto& Field : JsonObject->Values)
	{
		FString FieldName = Field.Key;
		if (FieldName != TEXT("Id") && FieldName != TEXT("Type") && FieldName != TEXT("Title") && 
			FieldName != TEXT("Searchable") && FieldName != TEXT("Options") && FieldName != TEXT("OnClick"))
		{
			FString FieldValue;
			if (Field.Value->TryGetString(FieldValue))
			{
				OutConfig.AdditionalParams.Add(FieldName, FieldValue);
			}
		}
	}

	// 验证必要字段
	if (OutConfig.Type.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Widget config missing 'Type' field"));
		return false;
	}

	return true;
}