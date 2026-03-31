// Fill out your copyright notice in the Description page of Project Settings.

#include "IntegrationExample.h"
#include "WidgetGenerator.h"
#include "SlateBasics.h"
#include "Widgets/Layout/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SVerticalBox.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"

AIntegrationExample::AIntegrationExample()
{
	PrimaryActorTick.bCanEverTick = true;
	bUIVisible = false;
}

void AIntegrationExample::BeginPlay()
{
	Super::BeginPlay();

	// 初始化控件系统
	InitializeWidgetSystem();

	// 创建默认UI
	CreateDynamicUI();
}

void AIntegrationExample::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 清理UI资源
	CleanupUI();

	Super::EndPlay(EndPlayReason);
}

void AIntegrationExample::InitializeWidgetSystem()
{
	// 创建控件生成器
	WidgetGenerator = NewObject<UWidgetGenerator>(this);
	
	// 初始化（注册所有控件类型）
	WidgetGenerator->Initialize();

	UE_LOG(LogTemp, Log, TEXT("Widget system initialized successfully"));
}

void AIntegrationExample::CreateDynamicUI()
{
	// 使用默认配置文件
	FString DefaultConfigPath = FPaths::ProjectDir() / TEXT("WidgetType.json");
	
	CreateUIFromConfig(DefaultConfigPath);
}

void AIntegrationExample::CreateUIFromConfig(const FString& ConfigPath)
{
	if (!WidgetGenerator)
	{
		UE_LOG(LogTemp, Error, TEXT("WidgetGenerator not initialized"));
		return;
	}

	// 检查配置文件是否存在
	if (!FPaths::FileExists(ConfigPath))
	{
		UE_LOG(LogTemp, Warning, TEXT("Config file not found: %s"), *ConfigPath);
		
		// 创建默认配置文件
		FString DefaultConfig = R"({
			"Widgets": [
				{
					"Id": "TitleLabel",
					"Type": "Label",
					"Title": "Dynamic UI System",
					"FontSize": "24"
				},
				{
					"Id": "StartButton",
					"Type": "Button",
					"Title": "Start Game",
					"OnClick": "OnStartGame"
				},
				{
					"Id": "OptionsCombo",
					"Type": "ComboBox",
					"Title": "Options",
					"Searchable": true
				}
			]
		})";
		
		// 保存默认配置
		FFileHelper::SaveStringToFile(DefaultConfig, *ConfigPath);
		UE_LOG(LogTemp, Log, TEXT("Created default config file: %s"), *ConfigPath);
	}

	// 清理现有UI
	CleanupUI();

	// 生成控件
	TArray<TSharedPtr<SWidget>> Widgets;
	if (WidgetGenerator->GenerateWidgetsFromConfig(ConfigPath, Widgets))
	{
		CurrentWidgets = Widgets;
		UE_LOG(LogTemp, Log, TEXT("Generated %d widgets from config: %s"), Widgets.Num(), *ConfigPath);
		
		// 创建UI容器
		CreateUIContainer();
		
		// 显示UI
		ShowUI(true);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to generate widgets from config: %s"), *ConfigPath);
	}
}

void AIntegrationExample::ShowUI(bool bShow)
{
	if (bShow == bUIVisible)
	{
		return; // 状态未改变
	}

	bUIVisible = bShow;

	if (bUIVisible)
	{
		AddUIToViewport();
	}
	else
	{
		RemoveUIFromViewport();
	}

	UE_LOG(LogTemp, Log, TEXT("UI visibility changed to: %s"), bUIVisible ? TEXT("Visible") : TEXT("Hidden"));
}

void AIntegrationExample::UpdateUIConfig(const FString& NewConfigPath)
{
	if (NewConfigPath.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Empty config path provided"));
		return;
	}

	// 重新创建UI
	CreateUIFromConfig(NewConfigPath);
}

void AIntegrationExample::HandleWidgetEvent(const FString& WidgetId, const FString& EventName)
{
	UE_LOG(LogTemp, Log, TEXT("Widget event: WidgetId=%s, EventName=%s"), *WidgetId, *EventName);

	// 根据控件ID和事件名称处理不同的逻辑
	if (EventName == "OnClick")
	{
		if (WidgetId == "StartButton")
		{
			// 开始游戏逻辑
			UE_LOG(LogTemp, Log, TEXT("Start game button clicked"));
		}
		else if (WidgetId == "OptionsButton")
		{
			// 打开选项菜单
			UE_LOG(LogTemp, Log, TEXT("Options button clicked"));
		}
	}
	else if (EventName == "OnValueChanged")
	{
		// 处理值变化事件
		UE_LOG(LogTemp, Log, TEXT("Value changed for widget: %s"), *WidgetId);
	}
}

void AIntegrationExample::CreateUIContainer()
{
	// 创建垂直布局容器
	TSharedPtr<SVerticalBox> VerticalBox = SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(10.0f)
		.HAlign(HAlign_Center)
		[
			SNew(STextBlock)
				.Text(FText::FromString(TEXT("Dynamic UI Example")))
				.Font(FCoreStyle::Get().GetFontStyle("EmbossedText"))
				.ColorAndOpacity(FLinearColor::Yellow)
		];

	// 添加生成的控件
	for (const TSharedPtr<SWidget>& Widget : CurrentWidgets)
	{
		if (Widget.IsValid())
		{
			VerticalBox->AddSlot()
				.AutoHeight()
				.Padding(5.0f)
				.HAlign(HAlign_Center)
				[
					Widget.ToSharedRef()
				];
		}
	}

	// 创建UI容器
	UIContainer = SNew(SOverlay)
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.BorderBackgroundColor(FLinearColor(0.1f, 0.1f, 0.1f, 0.9f))
				.Padding(FMargin(30.0f))
				[
					SNew(SBox)
						.WidthOverride(400.0f)
						[
							VerticalBox.ToSharedRef()
						]
				]
		];
}

void AIntegrationExample::AddUIToViewport()
{
	if (!UIContainer.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("UI container not created"));
		return;
	}

	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->AddViewportWidgetContent(
			UIContainer.ToSharedRef(),
			MAX_int32 // 最高Z序
		);

		UE_LOG(LogTemp, Log, TEXT("UI added to viewport"));
	}
}

void AIntegrationExample::RemoveUIFromViewport()
{
	if (!UIContainer.IsValid())
	{
		return;
	}

	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(
			UIContainer.ToSharedRef()
		);

		UE_LOG(LogTemp, Log, TEXT("UI removed from viewport"));
	}
}

void AIntegrationExample::CleanupUI()
{
	// 从视口移除UI
	RemoveUIFromViewport();

	// 清理控件引用
	CurrentWidgets.Empty();
	UIContainer.Reset();

	// 清理生成器中的控件
	if (WidgetGenerator)
	{
		WidgetGenerator->ClearGeneratedWidgets();
	}

	UE_LOG(LogTemp, Log, TEXT("UI resources cleaned up"));
}

FReply AIntegrationExample::HandleButtonClick(const FString& ButtonId)
{
	// 处理按钮点击
	HandleWidgetEvent(ButtonId, TEXT("OnClick"));
	
	return FReply::Handled();
}