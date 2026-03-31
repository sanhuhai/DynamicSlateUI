// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "WidgetGenerator.h"
#include "UINewStructureExample.generated.h"

/**
 * 新结构UI示例：展示如何使用Tab->Line->Widgets层级结构
 */
UCLASS()
class CLAW_API AUINewStructureExample : public AHUD
{
	GENERATED_BODY()

public:
	AUINewStructureExample();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	/**
	 * 创建完整UI结构（包含多个Tab）
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CreateFullUI();

	/**
	 * 从配置文件创建完整UI
	 * @param ConfigFilePath 配置文件路径
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CreateUIFromConfig(const FString& ConfigFilePath);

	/**
	 * 显示/隐藏UI
	 * @param bShow 是否显示
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowUI(bool bShow);

	/**
	 * 获取当前UI配置
	 * @return UI配置
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	FUIConfig GetCurrentUIConfig() const { return CurrentUIConfig; }

	/**
	 * 获取指定Tab的配置
	 * @param TabIndex Tab索引
	 * @return Tab配置，无效索引返回空配置
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	FTabConfig GetTabConfig(int32 TabIndex) const;

	/**
	 * 获取指定行的配置
	 * @param TabIndex Tab索引
	 * @param LineIndex 行索引
	 * @return 行配置，无效索引返回空配置
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	FLineConfig GetLineConfig(int32 TabIndex, int32 LineIndex) const;

private:
	// 控件生成器
	UPROPERTY()
	UWidgetGenerator* WidgetGenerator;

	// 当前UI配置
	FUIConfig CurrentUIConfig;

	// 生成的UI控件
	TArray<TSharedPtr<SWidget>> GeneratedUIWidgets;

	// UI主容器
	TSharedPtr<SVerticalBox> UIMainContainer;

	// 当前显示的UI是否可见
	bool bUIVisible;

	/**
	 * 初始化UI系统
	 */
	void InitializeUISystem();

	/**
	 * 创建UI主容器
	 */
	void CreateUIMainContainer();

	/**
	 * 生成并显示指定Tab
	 * @param TabIndex Tab索引
	 */
	void GenerateAndShowTab(int32 TabIndex);

	/**
	 * 生成并显示指定行
	 * @param TabIndex Tab索引
	 * @param LineIndex 行索引
	 */
	void GenerateAndShowLine(int32 TabIndex, int32 LineIndex);

	/**
	 * 将UI添加到游戏视口
	 */
	void AddUIToViewport();

	/**
	 * 从游戏视口移除UI
	 */
	void RemoveUIFromViewport();

	/**
	 * 清理UI资源
	 */
	void CleanupUI();

	/**
	 * 创建Tab选择器（用于在不同Tab之间切换）
	 */
	TSharedPtr<SWidget> CreateTabSelector();

	/**
	 * 切换显示指定Tab
	 * @param TabIndex Tab索引
	 */
	void SwitchToTab(int32 TabIndex);

	/**
	 * 处理Tab切换事件
	 */
	FReply HandleTabSwitch(int32 NewTabIndex);
};