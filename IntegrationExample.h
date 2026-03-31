// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "IntegrationExample.generated.h"

/**
 * 集成示例：在游戏HUD中使用控件生成系统
 */
UCLASS()
class CLAW_API AIntegrationExample : public AHUD
{
	GENERATED_BODY()

public:
	AIntegrationExample();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	/**
	 * 创建动态UI
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CreateDynamicUI();

	/**
	 * 从指定配置文件创建UI
	 * @param ConfigPath 配置文件路径
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CreateUIFromConfig(const FString& ConfigPath);

	/**
	 * 显示/隐藏UI
	 * @param bShow 是否显示
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowUI(bool bShow);

	/**
	 * 更新UI配置
	 * @param NewConfigPath 新的配置文件路径
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateUIConfig(const FString& NewConfigPath);

	/**
	 * 处理控件事件
	 * @param WidgetId 控件ID
	 * @param EventName 事件名称
	 */
	UFUNCTION(BlueprintCallable, Category = "UI")
	void HandleWidgetEvent(const FString& WidgetId, const FString& EventName);

private:
	// 控件生成器
	UPROPERTY()
	class UWidgetGenerator* WidgetGenerator;

	// 当前显示的控件
	TArray<TSharedPtr<class SWidget>> CurrentWidgets;

	// UI容器
	TSharedPtr<class SOverlay> UIContainer;

	// UI是否可见
	bool bUIVisible;

	/**
	 * 初始化控件系统
	 */
	void InitializeWidgetSystem();

	/**
	 * 创建UI容器
	 */
	void CreateUIContainer();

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
	 * 处理按钮点击事件
	 */
	FReply HandleButtonClick(const FString& ButtonId);
};