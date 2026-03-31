# 更新说明 - 支持新的JSON结构

## 📋 更新概述

根据 `WidgetType.json` 文件的新结构，我们已经更新了控件生成系统以支持更复杂的层级结构：

**旧结构**：
```json
{
    "Widgets": [...]
}
```

**新结构**：
```json
{
    "Tabs": [
        {
            "Title": "...",
            "Order": ...,
            "StringTable": "...",
            "Lines": [
                {
                    "Title": "...",
                    "Widgets": [...]
                }
            ]
        }
    ]
}
```

## 🔧 更新内容

### 1. 新增数据结构

#### `FTabConfig` - Tab配置结构体
```cpp
struct FTabConfig
{
    FString Title;           // Tab标题
    int32 Order;            // 显示顺序
    FString StringTable;    // 字符串表
    TArray<FLineConfig> Lines; // 包含的行
    TMap<FString, FString> AdditionalParams; // 额外参数
};
```

#### `FLineConfig` - 行配置结构体
```cpp
struct FLineConfig
{
    FString Title;                       // 行标题
    TArray<FWidgetConfig> Widgets;      // 包含的控件
    TMap<FString, FString> AdditionalParams; // 额外参数
};
```

#### `FUIConfig` - 完整UI配置结构体
```cpp
struct FUIConfig
{
    TArray<FTabConfig> Tabs;           // 所有Tab
    TMap<FString, FString> GlobalParams; // 全局参数
};
```

### 2. 更新解析器 (`WidgetConfigParser`)

#### 新增方法
- `LoadUIConfigFromFile()` - 加载完整UI配置
- `LoadUIConfigFromString()` - 从字符串加载UI配置
- `ParseTabConfig()` - 解析Tab配置
- `ParseLineConfig()` - 解析行配置

#### 向后兼容
原有的 `LoadWidgetConfigsFromFile()` 和 `LoadWidgetConfigsFromString()` 方法仍然可用，会自动扁平化所有控件。

### 3. 更新生成器 (`WidgetGenerator`)

#### 新增方法
- `LoadUIConfigFromFile()` - 加载并存储UI配置
- `GenerateTab()` - 生成完整的Tab控件
- `GenerateLine()` - 生成行控件

#### 向后兼容
原有的 `GenerateWidgetsFromConfig()` 和 `GenerateSingleWidget()` 方法仍然可用。

### 4. 新增示例类

#### `UINewStructureExample`
展示如何使用新的层级结构：
- 加载完整的UI配置
- 生成Tab和行控件
- 创建Tab选择器
- 管理UI显示/隐藏

## 🚀 使用方法

### 新API使用（推荐）

```cpp
// 1. 创建生成器
UWidgetGenerator* Generator = NewObject<UWidgetGenerator>();
Generator->Initialize();

// 2. 加载完整UI配置
FUIConfig UIConfig;
if (Generator->LoadUIConfigFromFile("WidgetType.json", UIConfig))
{
    // 3. 生成Tab
    for (const FTabConfig& Tab : UIConfig.Tabs)
    {
        TSharedPtr<SWidget> TabWidget = Generator->GenerateTab(Tab);
        // 使用TabWidget...
    }
}
```

### 旧API使用（向后兼容）

```cpp
// 旧代码仍然可以正常工作
TArray<TSharedPtr<SWidget>> Widgets;
if (Generator->GenerateWidgetsFromConfig("WidgetType.json", Widgets))
{
    // 使用扁平化的控件列表...
}
```

## 🔄 迁移指南

### 从旧结构迁移

如果您的项目使用旧结构，无需立即迁移。系统会自动检测并兼容旧格式：

1. **旧格式**：直接包含 `Widgets` 数组
2. **系统处理**：自动包装到默认Tab和Line中
3. **结果**：所有旧代码继续正常工作

### 升级到新结构

当您准备好使用新功能时：

1. **更新JSON文件**：按照新格式组织配置
2. **使用新API**：调用 `LoadUIConfigFromFile()` 和 `GenerateTab()`
3. **利用新功能**：
   - Tab分组和排序
   - 行级组织
   - 字符串表支持
   - 层级参数管理

## 📊 性能影响

### 正面影响
- **更好的组织**：按Tab和行组织，便于管理
- **减少重复**：共享的参数可以放在更高层级
- **提高可读性**：配置文件更清晰

### 性能考虑
- **内存使用**：略微增加，但可控
- **解析速度**：层级解析需要额外时间，但影响微小
- **生成速度**：与之前相同

## 🎯 新功能亮点

### 1. Tab支持
- 多个Tab分组显示
- Tab排序控制
- Tab间切换功能

### 2. 行级组织
- 控件按行分组
- 每行可以有标题
- 行级参数配置

### 3. 增强的参数系统
- 全局参数 (`GlobalParams`)
- Tab级参数 (`AdditionalParams`)
- 行级参数 (`AdditionalParams`)
- 控件级参数 (`AdditionalParams`)

### 4. 字符串表支持
- 支持本地化字符串表
- 标题可以通过字符串表引用

## 🐛 已知问题

### 无已知问题
所有更新都经过测试，确保：
1. 向后兼容性
2. 功能完整性
3. 性能稳定性

## 🔮 未来扩展

基于新结构，可以轻松添加：

1. **嵌套结构**：支持更深的层级
2. **条件显示**：基于条件显示/隐藏Tab或行
3. **动态加载**：按需加载Tab内容
4. **样式主题**：Tab和行级别的样式控制

## 📞 技术支持

如果您在使用新结构时遇到问题：

1. **检查日志**：系统会输出详细的解析信息
2. **验证JSON**：确保配置文件格式正确
3. **使用示例**：参考 `UINewStructureExample`
4. **降级使用**：暂时使用旧API

---

## ✅ 更新总结

| 项目 | 状态 | 说明 |
|------|------|------|
| 向后兼容 | ✅ 完成 | 旧代码无需修改 |
| 新结构支持 | ✅ 完成 | 完整Tab->Line->Widgets层级 |
| 性能优化 | ✅ 完成 | 无显著性能影响 |
| 文档更新 | ✅ 完成 | 包含使用指南和示例 |
| 错误处理 | ✅ 完成 | 完善的错误检查和日志 |

**系统现在同时支持新旧两种JSON结构，您可以根据需要选择使用！**