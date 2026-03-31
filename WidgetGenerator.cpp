// Fill out your copyright notice in the Description page of Project Settings.

#include "WidgetGenerator.h"
#include "ButtonWidgetFactory.h"
#include "LabelWidgetFactory.h"
#include "ComboBoxWidgetFactory.h"
#include "LineBreakWidgetFactory.h"
#include "SlateBasics.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Engine/Engine.h"

UWidgetGenerator::UWidgetGenerator()
{
	// 创建解析器和工厂实例
	ConfigParser = NewObject<UWidgetConfigParser>(this);
	WidgetFactory = NewObject<UWidgetFactory>(this);
}

void UWidgetGenerator::Initialize()
{
	// 注册所有控件工厂类型
	// 这些静态构造函数会自动注册到WidgetTypeMap中
	
	// 创建工厂实例以触发静态构造函数
	UButtonWidgetFactory* ButtonFactory = NewObject<UButtonWidgetFactory>(this);
	ULabelWidgetFactory* LabelFactory = NewObject<ULabelWidgetFactory>(this);
	UComboBoxWidgetFactory* ComboBoxFactory = NewObject<UComboBoxWidgetFactory>(this);
	ULineBreakWidgetFactory* LineBreakFactory = NewObject<ULineBreakWidgetFactory>(this);

	// 获取已注册的类型并打印日志
	TArray<FString> RegisteredTypes = UWidgetFactory::GetRegisteredWidgetTypes();
	UE_LOG(LogTemp, Log, TEXT("WidgetGenerator initialized. Registered types:"));
	for (const FString& Type : RegisteredTypes)
	{
		UE_LOG(LogTemp, Log, TEXT("  - %s"), *Type);
	}
}

bool UWidgetGenerator::LoadUIConfigFromFile(const FString& ConfigFilePath, FUIConfig& OutUIConfig)
{
	// 清空现有配置
	LoadedUIConfig = FUIConfig();
	LoadedWidgetConfigs.Empty();

	// 加载UI配置
	if (!ConfigParser->LoadUIConfigFromFile(ConfigFilePath, LoadedUIConfig))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load UI config from: %s"), *ConfigFilePath);
		return false;
	}

	// 同时扁平化控件配置（向后兼容）
	for (const FTabConfig& Tab : LoadedUIConfig.Tabs)
	{
		for (const FLineConfig& Line : Tab.Lines)
		{
			LoadedWidgetConfigs.Append(Line.Widgets);
		}
	}

	OutUIConfig = LoadedUIConfig;
	UE_LOG(LogTemp, Log, TEXT("Loaded UI config with %d tabs, %d total widgets"), 
		LoadedUIConfig.Tabs.Num(), LoadedWidgetConfigs.Num());
	
	return true;
}

TSharedPtr<SWidget> UWidgetGenerator::GenerateTab(const FTabConfig& TabConfig)
{
	// 创建Tab容器
	TSharedPtr<SVerticalBox> TabContainer = SNew(SVerticalBox);

	// 添加Tab标题
	if (!TabConfig.Title.IsEmpty())
	{
		TabContainer->AddSlot()
			.AutoHeight()
			.Padding(5.0f, 10.0f, 5.0f, 5.0f)
			.HAlign(HAlign_Center)
			[
				SNew(STextBlock)
					.Text(FText::FromString(TabConfig.Title))
					.Font(FCoreStyle::Get().GetFontStyle("EmbossedText"))
					.ColorAndOpacity(FLinearColor::Yellow)
			];
	}

	// 生成所有行
	for (const FLineConfig& Line : TabConfig.Lines)
	{
		TSharedPtr<SWidget> LineWidget = GenerateLine(Line);
		if (LineWidget.IsValid())
		{
			TabContainer->AddSlot()
				.AutoHeight()
				.Padding(10.0f, 5.0f)
				[
					LineWidget.ToSharedRef()
				];
		}
	}

	// 包装在边框内
	TSharedPtr<SBorder> TabWidget = SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
		.BorderBackgroundColor(FLinearColor(0.15f, 0.15f, 0.15f, 0.9f))
		.Padding(FMargin(15.0f))
		[
			TabContainer.ToSharedRef()
		];

	return TabWidget;
}

TSharedPtr<SWidget> UWidgetGenerator::GenerateLine(const FLineConfig& LineConfig)
{
	// 创建行容器
	TSharedPtr<SHorizontalBox> LineContainer = SNew(SHorizontalBox);

	// 添加行标题（如果有）
	if (!LineConfig.Title.IsEmpty())
	{
		LineContainer->AddSlot()
			.AutoWidth()
			.Padding(0.0f, 0.0f, 10.0f, 0.0f)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
					.Text(FText::FromString(LineConfig.Title))
					.Font(FCoreStyle::Get().GetFontStyle("NormalFont"))
					.ColorAndOpacity(FLinearColor::White)
			];
	}

	// 生成所有控件
	for (const FWidgetConfig& WidgetConfig : LineConfig.Widgets)
	{
		TSharedPtr<SWidget> Widget = GenerateSingleWidget(WidgetConfig);
		if (Widget.IsValid())
		{
			LineContainer->AddSlot()
				.AutoWidth()
				.Padding(5.0f, 0.0f)
				.VAlign(VAlign_Center)
				[
					Widget.ToSharedRef()
				];
		}
	}

	// 包装在简单容器内
	TSharedPtr<SBox> LineWidget = SNew(SBox)
		.MinDesiredWidth(200.0f)
		[
			LineContainer.ToSharedRef()
		];

	return LineWidget;
}

bool UWidgetGenerator::GenerateWidgetsFromConfig(const FString& ConfigFilePath, TArray<TSharedPtr<SWidget>>& OutWidgets)
{
	// 清空输出数组
	OutWidgets.Empty();
	GeneratedWidgets.Empty();

	// 加载配置文件（向后兼容模式）
	if (!ConfigParser->LoadWidgetConfigsFromFile(ConfigFilePath, LoadedWidgetConfigs))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load widget configs from: %s"), *ConfigFilePath);
		return false;
	}

	// 生成所有控件
	for (const FWidgetConfig& Config : LoadedWidgetConfigs)
	{
		TSharedPtr<SWidget> Widget = GenerateSingleWidget(Config);
		if (Widget.IsValid())
		{
			OutWidgets.Add(Widget);
			GeneratedWidgets.Add(Widget);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to generate widget: Type=%s, Title=%s"), 
				*Config.Type, *Config.Title);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Successfully generated %d widgets from config"), OutWidgets.Num());
	return OutWidgets.Num() > 0;
}

bool UWidgetGenerator::GenerateAndAddToContainer(const FString& ConfigFilePath, TSharedPtr<SVerticalBox> ContainerWidget)
{
	if (!ContainerWidget.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid container widget"));
		return false;
	}

	// 生成控件（向后兼容模式）
	TArray<TSharedPtr<SWidget>> Widgets;
	if (!GenerateWidgetsFromConfig(ConfigFilePath, Widgets))
	{
		return false;
	}

	// 添加到容器
	for (const TSharedPtr<SWidget>& Widget : Widgets)
	{
		if (Widget.IsValid())
		{
			ContainerWidget->AddSlot()
				.AutoHeight()
				.Padding(2.0f)
				[
					Widget.ToSharedRef()
				];
		}
	}

	return true;
}

TSharedPtr<SWidget> UWidgetGenerator::GenerateSingleWidget(const FWidgetConfig& WidgetConfig)
{
	if (WidgetConfig.Type.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("Widget config has empty type"));
		return nullptr;
	}

	// 使用工厂创建控件
	TSharedPtr<SWidget> Widget = UWidgetFactory::CreateWidget(
		WidgetConfig.Type,
		WidgetConfig.Title,
		WidgetConfig.AdditionalParams
	);

	if (Widget.IsValid())
	{
		UE_LOG(LogTemp, Log, TEXT("Generated widget: Type=%s, Title=%s"), 
			*WidgetConfig.Type, *WidgetConfig.Title);
		
		// 可以添加一些默认样式
		// 例如：设置边距、对齐方式等
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Factory failed to create widget: Type=%s"), *WidgetConfig.Type);
	}

	return Widget;
}

void UWidgetGenerator::ClearGeneratedWidgets()
{
	GeneratedWidgets.Empty();
	UE_LOG(LogTemp, Log, TEXT("Cleared all generated widgets"));
}