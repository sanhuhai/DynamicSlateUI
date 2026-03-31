// Fill out your copyright notice in the Description page of Project Settings.

#include "WidgetExampleUsage.h"
#include "WidgetGenerator.h"
#include "SlateBasics.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Engine/Engine.h"

AWidgetExampleUsage::AWidgetExampleUsage()
{
	PrimaryActorTick.bCanEverTick = true;

	// 创建控件生成器
	WidgetGenerator = CreateDefaultSubobject<UWidgetGenerator>(TEXT("WidgetGenerator"));
}

void AWidgetExampleUsage::BeginPlay()
{
	Super::BeginPlay();
	
	// 初始化控件生成器
	if (WidgetGenerator)
	{
		WidgetGenerator->Initialize();
	}
}

void AWidgetExampleUsage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWidgetExampleUsage::CreateAndShowWidgets()
{
	// 使用默认配置文件路径
	FString ConfigFilePath = FPaths::ProjectContentDir() / TEXT("Config/WidgetType.json");
	
	// 如果文件不存在，使用项目根目录的文件
	if (!FPaths::FileExists(ConfigFilePath))
	{
		ConfigFilePath = FPaths::ProjectDir() / TEXT("WidgetType.json");
	}

	CreateWidgetsFromFile(ConfigFilePath);
}

void AWidgetExampleUsage::CreateWidgetsFromFile(const FString& ConfigFilePath)
{
	if (!WidgetGenerator)
	{
		UE_LOG(LogTemp, Error, TEXT("WidgetGenerator not initialized"));
		return;
	}

	if (!FPaths::FileExists(ConfigFilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Config file does not exist: %s"), *ConfigFilePath);
		return;
	}

	// 生成控件
	TArray<TSharedPtr<SWidget>> Widgets;
	if (WidgetGenerator->GenerateWidgetsFromConfig(ConfigFilePath, Widgets))
	{
		CreatedWidgets = Widgets;
		UE_LOG(LogTemp, Log, TEXT("Successfully created %d widgets"), Widgets.Num());
		
		// 创建示例窗口来显示控件
		CreateExampleWindow();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create widgets from config: %s"), *ConfigFilePath);
	}
}

void AWidgetExampleUsage::CreateExampleWindow()
{
	// 创建垂直布局容器
	TSharedPtr<SVerticalBox> VerticalBox = SNew(SVerticalBox);

	// 将生成的控件添加到容器
	for (const TSharedPtr<SWidget>& Widget : CreatedWidgets)
	{
		if (Widget.IsValid())
		{
			VerticalBox->AddSlot()
				.AutoHeight()
				.Padding(5.0f)
				.HAlign(HAlign_Fill)
				[
					Widget.ToSharedRef()
				];
		}
	}

	// 创建窗口
	TSharedPtr<SBorder> Window = SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
		.BorderBackgroundColor(FLinearColor(0.1f, 0.1f, 0.1f, 0.8f))
		.Padding(FMargin(20.0f))
		[
			SNew(SBox)
				.WidthOverride(400.0f)
				[
					VerticalBox.ToSharedRef()
				]
		];

	// 在实际项目中，这里应该将窗口添加到游戏视口或Slate应用
	// 示例：打印日志表示窗口已创建
	UE_LOG(LogTemp, Log, TEXT("Created example window with %d widgets"), CreatedWidgets.Num());
	
	// 注意：在实际UE4项目中，需要使用Slate应用或游戏视口来显示窗口
	// 这里只是示例代码，实际集成需要根据项目结构调整
}