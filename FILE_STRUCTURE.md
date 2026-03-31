# 文件结构说明

## 📁 项目根目录结构

```
Claw/
├── 📄 README.md                          # 完整使用文档
├── 📄 QUICK_START.md                     # 快速启动指南
├── 📄 FILE_STRUCTURE.md                  # 本文件结构说明
├── 📄 WidgetType.json                    # 控件配置示例文件
├── 📄 Claw.Build.cs                      # 项目构建配置
├── 📄 Claw.h/.cpp                        # 模块头文件和实现
├── 📄 README_WIDGET_SYSTEM.md            # 系统技术文档
│
├── 🔧 核心系统文件
│   ├── 📄 WidgetFactory.h/.cpp           # 控件工厂基类（反射机制核心）
│   ├── 📄 WidgetConfigParser.h/.cpp      # JSON配置文件解析器
│   └── 📄 WidgetGenerator.h/.cpp         # 主生成器（整合所有功能）
│
├── 🎛️ 控件工厂实现
│   ├── 📄 ButtonWidgetFactory.h/.cpp     # Button控件工厂
│   ├── 📄 LabelWidgetFactory.h/.cpp      # Label控件工厂
│   ├── 📄 ComboBoxWidgetFactory.h/.cpp   # ComboBox控件工厂
│   └── 📄 LineBreakWidgetFactory.h/.cpp  # LineBreak控件工厂
│
├── 🎮 示例和集成
│   ├── 📄 WidgetExampleUsage.h/.cpp      # 基础使用示例
│   └── 📄 IntegrationExample.h/.cpp      # 完整集成示例
│
└── 📦 构建和配置
    └── 📄 Claw.Build.cs                  # 模块依赖配置
```

## 📄 文件详细说明

### 1. 核心系统文件

#### `WidgetFactory.h/.cpp`
**作用**：控件工厂基类，实现反射机制的核心
**关键功能**：
- 类型注册和查找系统
- 动态工厂实例创建
- 控件创建接口定义

#### `WidgetConfigParser.h/.cpp`
**作用**：JSON配置文件解析器
**关键功能**：
- 解析 `WidgetType.json` 文件
- 验证配置格式和完整性
- 转换为内部数据结构

#### `WidgetGenerator.h/.cpp`
**作用**：主生成器，整合所有功能
**关键功能**：
- 管理控件生成流程
- 提供高级API接口
- 处理错误和异常

### 2. 控件工厂实现

#### `ButtonWidgetFactory.h/.cpp`
**作用**：创建按钮控件
**支持的配置字段**：
- `Title`：按钮文本
- `OnClick`：点击回调函数名
- `Style`：样式名称
- `Enabled`：是否启用

#### `LabelWidgetFactory.h/.cpp`
**作用**：创建文本标签控件
**支持的配置字段**：
- `Title`：标签文本
- `FontSize`：字体大小
- `Color`：文本颜色
- `Alignment`：对齐方式

#### `ComboBoxWidgetFactory.h/.cpp`
**作用**：创建组合框控件
**支持的配置字段**：
- `Title`：组合框标题
- `Searchable`：是否可搜索
- `Options`：选项数据源
- `Width`：宽度设置

#### `LineBreakWidgetFactory.h/.cpp`
**作用**：创建换行/分隔符控件
**支持的配置字段**：
- `Height`：高度（像素）
- `Color`：分隔线颜色
- `Style`：线条样式

### 3. 示例和集成文件

#### `WidgetExampleUsage.h/.cpp`
**作用**：基础使用示例
**使用场景**：快速测试和了解系统基本功能

#### `IntegrationExample.h/.cpp`
**作用**：完整集成示例
**使用场景**：实际项目集成参考，包含完整的生命周期管理

### 4. 配置和构建文件

#### `WidgetType.json`
**作用**：控件配置文件
**格式**：JSON格式，定义UI布局和控件属性

#### `Claw.Build.cs`
**作用**：项目构建配置
**关键配置**：模块依赖（Slate、Json、JsonUtilities等）

#### `Claw.h/.cpp`
**作用**：游戏模块实现
**功能**：模块初始化和日志系统

## 🔗 文件依赖关系

```
WidgetType.json
    ↓
WidgetConfigParser (解析配置)
    ↓
WidgetGenerator (管理生成流程)
    ↓
WidgetFactory (工厂基类，反射机制)
    ↓
├── ButtonWidgetFactory (创建按钮)
├── LabelWidgetFactory (创建标签)
├── ComboBoxWidgetFactory (创建组合框)
└── LineBreakWidgetFactory (创建分隔线)
    ↓
WidgetExampleUsage / IntegrationExample (使用示例)
```

## 📊 代码统计

| 文件类型 | 数量 | 总行数（估算） |
|----------|------|----------------|
| 头文件 (.h) | 11 | ~1,200 行 |
| 实现文件 (.cpp) | 11 | ~2,500 行 |
| 配置文件 (.json) | 1 | ~50 行 |
| 文档文件 (.md) | 4 | ~1,000 行 |
| 构建文件 (.cs) | 1 | ~50 行 |
| **总计** | **28** | **~4,800 行** |

## 🎯 集成顺序建议

对于新项目集成，建议按以下顺序：

1. **第一步**：复制核心文件
   - `WidgetFactory.h/.cpp`
   - `WidgetConfigParser.h/.cpp`
   - `WidgetGenerator.h/.cpp`

2. **第二步**：复制需要的控件工厂
   - 根据需求选择：`ButtonWidgetFactory`、`LabelWidgetFactory`等

3. **第三步**：更新构建配置
   - 修改 `.Build.cs` 添加模块依赖

4. **第四步**：创建配置文件
   - 创建 `WidgetType.json` 或自定义配置文件

5. **第五步**：集成到代码
   - 参考 `IntegrationExample` 或自行集成

6. **第六步**：测试和扩展
   - 运行测试，根据需要添加自定义控件

## 🔄 更新和维护

### 添加新控件类型
1. 创建新的工厂类，继承自 `WidgetFactory`
2. 在构造函数中注册类型
3. 实现 `CreateWidgetImpl` 方法
4. 更新配置文件支持新字段

### 修改现有控件
1. 直接修改对应的工厂类
2. 更新配置解析器支持新字段
3. 测试兼容性

### 系统升级
1. 备份现有配置文件和代码
2. 替换核心系统文件
3. 测试现有功能
4. 逐步启用新功能

## 📦 打包和分发

### 作为独立模块
可以将系统打包为独立模块：
```
YourWidgetModule/
├── Public/
│   ├── WidgetFactory.h
│   ├── WidgetGenerator.h
│   └── ...
├── Private/
│   ├── WidgetFactory.cpp
│   ├── WidgetGenerator.cpp
│   └── ...
└── YourWidgetModule.Build.cs
```

### 集成到现有模块
直接复制文件到现有模块目录，更新依赖即可。

---

## 🎨 文件命名规范

所有文件遵循以下命名规范：
- **基类**：`WidgetFactory`（通用名称）
- **具体工厂**：`[类型]WidgetFactory`（如 `ButtonWidgetFactory`）
- **工具类**：`[功能]Parser/Generator`（如 `WidgetConfigParser`）
- **示例类**：`[功能]Example`（如 `IntegrationExample`）

---

**提示**：系统设计为高度模块化，您可以根据需要选择使用部分或全部功能。建议先从基本功能开始，逐步扩展。