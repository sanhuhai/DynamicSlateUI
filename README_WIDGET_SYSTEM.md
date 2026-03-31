# UE4.27 Slate控件生成系统

基于JSON配置动态生成UE4 Slate控件的反射系统。

## 系统概述

这个系统允许你通过JSON配置文件定义UI控件，然后使用反射机制动态创建对应的UE4 Slate控件。系统支持扩展，可以轻松添加新的控件类型。

## 文件结构

```
Claw/
├── WidgetType.json              # 控件配置示例文件
├── WidgetFactory.h/.cpp         # 控件工厂基类
├── ButtonWidgetFactory.h/.cpp   # Button控件工厂
├── LabelWidgetFactory.h/.cpp    # Label控件工厂
├── ComboBoxWidgetFactory.h/.cpp # ComboBox控件工厂
├── LineBreakWidgetFactory.h/.cpp# LineBreak控件工厂
├── WidgetConfigParser.h/.cpp    # JSON配置文件解析器
├── WidgetGenerator.h/.cpp       # 主控件生成器
├── WidgetExampleUsage.h/.cpp    # 示例使用类
└── README_WIDGET_SYSTEM.md      # 本说明文件
```

## JSON配置格式

### 基本结构
```json
{
    "Widgets": [
        {
            "Id": "Bufflds",
            "Type": "ComboBox",
            "Title": "$NGM_BuffIDs",
            "Searchable": true,
            "Options": "OnGetBuffIds"
        },
        {
            "Type": "Button",
            "Title": "$NGM_ApplyBuff",
            "OnClick": "OnApplyBuffById"
        },
        {
            "Type": "Label",
            "Title": "$NGM_ApplyBuff"
        },
        {
            "Type": "LineBreak",
            "Height": "20"
        }
    ]
}
```

### 字段说明
- **Id**: 控件唯一标识（可选）
- **Type**: 控件类型（必填），支持：`Button`、`Label`、`ComboBox`、`Combobox`、`LineBreak`
- **Title**: 控件显示文本
- **Searchable**: 是否可搜索（仅ComboBox）
- **Options**: 选项数据源标识（仅ComboBox）
- **OnClick**: 点击回调函数名（仅Button）
- **Height**: 高度（仅LineBreak，像素值）

## 使用方法

### 1. 基本使用

```cpp
// 创建控件生成器
UWidgetGenerator* WidgetGenerator = NewObject<UWidgetGenerator>();

// 初始化（注册所有控件类型）
WidgetGenerator->Initialize();

// 从配置文件生成控件
TArray<TSharedPtr<SWidget>> Widgets;
FString ConfigPath = FPaths::ProjectDir() / TEXT("WidgetType.json");
if (WidgetGenerator->GenerateWidgetsFromConfig(ConfigPath, Widgets))
{
    // 使用生成的控件...
}
```

### 2. 使用示例类

```cpp
// 在Actor或Component中
AWidgetExampleUsage* Example = NewObject<AWidgetExampleUsage>();
Example->CreateAndShowWidgets();
```

### 3. 添加到Slate容器

```cpp
// 创建垂直布局容器
TSharedPtr<SVerticalBox> VerticalBox = SNew(SVerticalBox);

// 生成并添加到容器
WidgetGenerator->GenerateAndAddToContainer(ConfigPath, VerticalBox);
```

## 扩展系统

### 添加新的控件类型

1. 创建新的工厂类，继承自 `UWidgetFactory`
2. 实现 `CreateWidgetImpl` 方法
3. 在构造函数中注册控件类型

```cpp
// 示例：创建新的CustomWidget工厂
UCLASS()
class UCustomWidgetFactory : public UWidgetFactory
{
    GENERATED_BODY()
    
public:
    UCustomWidgetFactory()
    {
        RegisterWidgetType(TEXT("CustomWidget"), StaticClass());
    }
    
protected:
    virtual TSharedPtr<SWidget> CreateWidgetImpl(
        const FString& Title,
        const TMap<FString, FString>& AdditionalParams
    ) override
    {
        // 创建自定义控件...
        return SNew(SCustomWidget)
            .Text(FText::FromString(Title));
    }
};
```

### 添加新的配置字段

1. 在 `FWidgetConfig` 结构体中添加新字段
2. 在 `UWidgetConfigParser::ParseWidgetConfig` 中解析新字段
3. 在工厂类中使用新字段

## 反射机制

系统使用UE4的反射系统来动态查找和创建控件工厂：

1. **类型注册**: 每个工厂类在构造函数中调用 `RegisterWidgetType` 注册自己
2. **类型查找**: `UWidgetFactory::FindFactoryByType` 通过类型名查找对应的工厂类
3. **动态创建**: 使用 `NewObject` 动态创建工厂实例
4. **控件生成**: 工厂实例创建对应的Slate控件

## 注意事项

1. **Slate控件生命周期**: Slate控件需要正确的生命周期管理，确保在适当的时候销毁
2. **线程安全**: 确保在游戏线程中创建和操作Slate控件
3. **内存管理**: 使用智能指针管理Slate控件引用
4. **性能考虑**: 大量动态创建控件可能影响性能，建议使用对象池或缓存

## 实际项目集成

在实际UE4项目中，你可能需要：

1. 将控件添加到游戏视口
2. 处理输入事件
3. 与游戏逻辑交互
4. 实现本地化（支持`$`前缀的文本键）
5. 添加样式和主题支持

## 示例输出

系统运行时会输出日志信息，包括：
- 已注册的控件类型
- 加载的配置文件
- 生成的控件数量
- 错误和警告信息

## 依赖项

- UE4.27或更高版本
- Slate模块
- Json模块
- JsonUtilities模块

## 许可证

根据项目要求设置相应的许可证。