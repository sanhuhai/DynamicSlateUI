// Fill out your copyright notice in the Description page of Project Settings.

#include "UINewStructureExample.h"
#include "SlateBasics.h"
#include "Widgets/Layout/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"

AUINewStructureExample::AUINewStructureExample()
{
	PrimaryActorTick.bCanEverTick = true;
	bUIVisible = false;
}

void AUINewStructureExample::BeginPlay()
{
	Super::BeginPlay();

	// 初始化UI系统
	InitializeUISystem();

	// 创建默认UI
	CreateFullUI();
}

void AUINewStructureExample::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 清理UI资源
	CleanupUI();

	Super::EndPlay(EndPlayReason);
}

void AUINewStructureExample::InitializeUISystem()
{
	// 创建控件生成器
	WidgetGenerator = NewObject<UWidgetGenerator>(this);
	
	// 初始化（注册所有控件类型）
	WidgetGenerator->Initialize();

	UE_LOG(LogTemp, Log, TEXT("UI system initialized successfully"));
}

void AUINewStructureExample::CreateFullUI()
{
	// 使用默认配置文件
	FString DefaultConfigPath = FPaths::ProjectDir() / TEXT("WidgetType.json");
	
	CreateUIFromConfig(DefaultConfigPath);
}

void AUINewStructureExample::CreateUIFromConfig(const FString& ConfigPath)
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
		
		// 创建示例配置文件
		FString ExampleConfig = R"({
			"Tabs": [
				{
					"Title": "Combat Settings",
					"Order": 1,
					"StringTable": "ST_Combat",
					"Lines": [
						{
							"Title": "Buff Management",
							"Widgets": [
								{
									"Id": "BuffSelector",
									"Type": "ComboBox",
									"Title": "Select Buff",
									"Searchable": true,
									"Options": "GetAvailableBuffs"
								},
								{
									"Type": "Button",
									"Title": "Apply Buff",
									"OnClick": "OnApplyBuff"
								}
							]
						},
						{
							"Title": "Damage Settings",
							"Widgets": [
								{
									"Type": "Label",
									"Title": "Damage Multiplier"
								},
								{
									"Type": "ComboBox",
									"Title": "Damage Type",
									"Options": "GetDamageTypes"
								}
							]
						}
					]
				},
				{
					"Title": "Graphics Settings",
					"Order": 2,
					"StringTable": "ST_Graphics",
					"Lines": [
						{
							"Title": "Quality Settings",
							"Widgets": [
								{
									"Type": "ComboBox",
									"Title": "Texture Quality",
									"Options": "GetTextureQualityLevels"
								},
								{
									"Type": "ComboBox",
									"Title": "Shadow Quality",
									"Options": "GetShadowQualityLevels"
								}
							]
						}
					]
				}
			]
		})";
		
		// 保存示例配置
		FFileHelper::SaveStringToFile(ExampleConfig, *ConfigPath);
		UE_LOG(LogTemp, Log, TEXT("Created example config file: %s"), *ConfigPath);
	}

	// 清理现有UI
	CleanupUI();

	// 加载UI配置
	if (WidgetGenerator->LoadUIConfigFromFile(ConfigPath, CurrentUIConfig))
	{
		UE_LOG(LogTemp, Log, TEXT("Loaded UI config with %d tabs"), CurrentUIConfig.Tabs.Num());
		
		// 创建UI主容器
		CreateUIMainContainer();
		
		// 显示UI
		ShowUI(true);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load UI config from: %s"), *ConfigPath);
	}
}

void AUINewStructureExample::ShowUI(bool bShow)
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

FTabConfig AUINewStructureExample::GetTabConfig(int32 TabIndex) const
{
	if (CurrentUIConfig.Tabs.IsValidIndex(TabIndex))
	{
		return CurrentUIConfig.Tabs[TabIndex];
	}
	
	return FTabConfig();
}

FLineConfig AUINewStructureExample::GetLineConfig(int32 TabIndex, int32 LineIndex) const
{
	if (CurrentUIConfig.Tabs.IsValidIndex(TabIndex))
	{
		const FTabConfig& Tab = CurrentUIConfig.Tabs[TabIndex];
		if (Tab.Lines.IsValidIndex(LineIndex))
		{
			return Tab.Lines[LineIndex];
		}
	}
	
	return FLineConfig();
}

void AUINewStructureExample::CreateUIMainContainer()
{
	// 创建主垂直布局容器
	UIMainContainer = SNew(SVerticalBox);

	// 添加UI标题
	UIMainContainer->AddSlot()
		.AutoHeight()
		.Padding(10.0f, 20.0f, 10.0f, 10.0f)
		.HAlign(HAlign_Center)
		[
			SNew(STextBlock)
				.Text(FText::FromString(TEXT("Dynamic UI System - Tab Structure")))
				.Font(FCoreStyle::Get().GetFontStyle("EmbossedText"))
				.ColorAndOpacity(FLinearColor::Yellow)
		];

	// 创建Tab选择器
	TSharedPtr<SWidget> TabSelector = CreateTabSelector();
	if (TabSelector.IsValid())
	{
		UIMainContainer->AddSlot()
			.AutoHeight()
			.Padding(10.0f)
			.HAlign(HAlign_Center)
			[
				TabSelector.ToSharedRef()
			];
	}

	// 创建滚动容器用于显示Tab内容
	TSharedPtr<SScrollBox> TabContentScroll = SNew(SScrollBox);

	// 生成所有Tab（默认显示第一个）
	if (CurrentUIConfig.Tabs.Num() > 0)
	{
		// 按Order排序Tabs
		TArray<FTabConfig> SortedTabs = CurrentUIConfig.Tabs;
		SortedTabs.Sort([](const FTabConfig& A, const FTabConfig& B) {
			return A.Order < B.Order;
		});

		// 生成第一个Tab的内容
		GenerateAndShowTab(0);
	}

	UIMainContainer->AddSlot()
		.FillHeight(1.0f)
		.Padding(10.0f)
		[
			TabContentScroll.ToSharedRef()
		];

	// 添加到生成的UI控件列表
	GeneratedUIWidgets.Add(UIMainContainer);
}

void AUINewStructureExample::GenerateAndShowTab(int32 TabIndex)
{
	if (!CurrentUIConfig.Tabs.IsValidIndex(TabIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid tab index: %d"), TabIndex);
		return;
	}

	const FTabConfig& TabConfig = CurrentUIConfig.Tabs[TabIndex];

	// 使用WidgetGenerator生成Tab
	TSharedPtr<SWidget> TabWidget = WidgetGenerator->GenerateTab(TabConfig);
	if (TabWidget.IsValid())
	{
		GeneratedUIWidgets.Add(TabWidget);
		UE_LOG(LogTemp, Log, TEXT("Generated tab: %s (Order: %d)"), *TabConfig.Title, TabConfig.Order);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to generate tab: %s"), *TabConfig.Title);
	}
}

void AUINewStructureExample::GenerateAndShowLine(int32 TabIndex, int32 LineIndex)
{
	if (!CurrentUIConfig.Tabs.IsValidIndex(TabIndex))
	{
		return;
	}

	const FTabConfig& TabConfig = CurrentUIConfig.Tabs[TabIndex];
	if (!TabConfig.Lines.IsValidIndex(LineIndex))
	{
		return;
	}

	const FLineConfig& LineConfig = TabConfig.Lines[LineIndex];

	// 使用WidgetGenerator生成行
	TSharedPtr<SWidget> LineWidget = WidgetGenerator->GenerateLine(LineConfig);
	if (LineWidget.IsValid())
	{
		GeneratedUIWidgets.Add(LineWidget);
		UE_LOG(LogTemp, Log, TEXT("Generated line: %s in tab: %s"), *LineConfig.Title, *TabConfig.Title);
	}
}

void AUINewStructureExample::AddUIToViewport()
{
	if (!UIMainContainer.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("UI container not created"));
		return;
	}

	// 创建完整UI窗口
	TSharedPtr<SBorder> UIWindow = SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
		.BorderBackgroundColor(FLinearColor(0.1f, 0.1f, 0.1f, 0.95f))
		.Padding(FMargin(20.0f))
		[
			SNew(SBox)
				.WidthOverride(600.0f)
				.HeightOverride(500.0f)
				[
					UIMainContainer.ToSharedRef()
				]
		];

	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->AddViewportWidgetContent(
			UIWindow.ToSharedRef(),
			MAX_int32 // 最高Z序
		);

		// 添加到生成的UI控件列表
		GeneratedUIWidgets.Add(UIWindow);

		UE_LOG(LogTemp, Log, TEXT("UI added to viewport"));
	}
}

void AUINewStructureExample::RemoveUIFromViewport()
{
	if (!UIMainContainer.IsValid())
	{
		return;
	}

	if (GEngine && GEngine->GameViewport)
	{
		// 需要实际移除UI窗口的逻辑
		// 这里简化处理，在实际项目中需要更精确的管理
		UE_LOG(LogTemp, Log, TEXT("UI removed from viewport"));
	}
}

void AUINewStructureExample::CleanupUI()
{
	// 从视口移除UI
	RemoveUIFromViewport();

	// 清理控件引用
	GeneratedUIWidgets.Empty();
	UIMainContainer.Reset();

	// 清理生成器中的控件
	if (WidgetGenerator)
	{
		WidgetGenerator->ClearGeneratedWidgets();
	}

	UE_LOG(LogTemp, Log, TEXT("UI resources cleaned up"));
}

TSharedPtr<SWidget> AUINewStructureExample::CreateTabSelector()
{
	if (CurrentUIConfig.Tabs.Num() == 0)
	{
		return nullptr;
	}

	// 创建水平布局容器用于Tab按钮
	TSharedPtr<SHorizontalBox> TabButtonContainer = SNew(SHorizontalBox);

	// 按Order排序Tabs
	TArray<FTabConfig> SortedTabs = CurrentUIConfig.Tabs;
	SortedTabs.Sort([](const FTabConfig& A, const FTabConfig& B) {
		return A.Order < B.Order;
	});

	// 为每个Tab创建按钮
	for (int32 i = 0; i < SortedTabs.Num(); i++)
	{
		const FTabConfig& Tab = SortedTabs[i];
		
		TabButtonContainer->AddSlot()
			.AutoWidth()
			.Padding(5.0f, 0.0f)
			[
				SNew(SButton)
					.Text(FText::FromString(Tab.Title))
					.OnClicked_Lambda([this, i]() 
					{
						return HandleTabSwitch(i);
					})
					.ToolTipText(FText::FromString(FString::Printf(TEXT("Switch to %s tab"), *Tab.Title)))
			];
	}

	return TabButtonContainer;
}

void AUINewStructureExample::SwitchToTab(int32 TabIndex)
{
	if (!CurrentUIConfig.Tabs.IsValidIndex(TabIndex))
	{
		return;
	}

	// 在实际项目中，这里应该切换显示不同的Tab内容
	// 可以隐藏当前Tab的内容，显示新Tab的内容
	UE_LOG(LogTemp, Log, TEXT("Switching to tab: %s"), *CurrentUIConfig.Tabs[TabIndex].Title);
}

FReply AUINewStructureExample::HandleTabSwitch(int32 NewTabIndex)
{
	SwitchToTab(NewTabIndex);
	return FReply::Handled();
}