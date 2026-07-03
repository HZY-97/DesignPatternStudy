# Design Pattern Study (C++)

> 一个面向学习与参考的 C++ 设计模式实现合集：完整覆盖 GoF 23 种经典设计模式，并补充 6 个工程实践中常用的现代模式。所有 demo 均为独立可执行程序，可以单独编译、运行、对照阅读。

---

## 目录

- [Design Pattern Study (C++)](#design-pattern-study-c)
  - [目录](#目录)
  - [1. 项目概览](#1-项目概览)
    - [1.1 用途](#11-用途)
    - [1.2 价值](#12-价值)
    - [1.3 覆盖范围](#13-覆盖范围)
  - [2. 目录结构](#2-目录结构)
  - [3. 编译与运行](#3-编译与运行)
    - [3.1 环境](#31-环境)
    - [3.2 构建](#32-构建)
    - [3.3 运行某个 demo](#33-运行某个-demo)
    - [3.4 批量运行](#34-批量运行)
  - [4. 模式总览](#4-模式总览)
  - [5. 创建型模式 (Creational)](#5-创建型模式-creational)
    - [5.1 Singleton 单例模式](#51-singleton-单例模式)
    - [5.2 Factory 工厂模式家族](#52-factory-工厂模式家族)
    - [5.3 Builder 建造者模式](#53-builder-建造者模式)
    - [5.4 Prototype 原型模式](#54-prototype-原型模式)
    - [5.5 Object Pool 对象池模式](#55-object-pool-对象池模式)
  - [6. 结构型模式 (Structural)](#6-结构型模式-structural)
    - [6.1 Adapter 适配器模式](#61-adapter-适配器模式)
    - [6.2 Bridge 桥接模式](#62-bridge-桥接模式)
    - [6.3 Composite 组合模式](#63-composite-组合模式)
    - [6.4 Decorator 装饰器模式](#64-decorator-装饰器模式)
    - [6.5 Facade 外观模式](#65-facade-外观模式)
    - [6.6 Flyweight 享元模式](#66-flyweight-享元模式)
    - [6.7 Proxy 代理模式](#67-proxy-代理模式)
  - [7. 行为型模式 (Behavioral)](#7-行为型模式-behavioral)
    - [7.1 Chain of Responsibility 责任链模式](#71-chain-of-responsibility-责任链模式)
    - [7.2 Command 命令模式](#72-command-命令模式)
    - [7.3 Interpreter 解释器模式](#73-interpreter-解释器模式)
    - [7.4 Iterator 迭代器模式](#74-iterator-迭代器模式)
    - [7.5 Mediator 中介者模式](#75-mediator-中介者模式)
    - [7.6 Memento 备忘录模式](#76-memento-备忘录模式)
    - [7.7 Observer 观察者模式](#77-observer-观察者模式)
    - [7.8 State 状态模式](#78-state-状态模式)
    - [7.9 Strategy 策略模式](#79-strategy-策略模式)
    - [7.10 Template Method 模板方法模式](#710-template-method-模板方法模式)
    - [7.11 Visitor 访问者模式](#711-visitor-访问者模式)
  - [8. 现代/工程模式](#8-现代工程模式)
    - [8.1 Dependency Injection 依赖注入](#81-dependency-injection-依赖注入)
    - [8.2 Null Object 空对象](#82-null-object-空对象)
    - [8.3 Object Pool 对象池](#83-object-pool-对象池)
    - [8.4 Repository 仓储模式](#84-repository-仓储模式)
    - [8.5 Event Bus 事件总线](#85-event-bus-事件总线)
    - [8.6 Service Locator 服务定位器](#86-service-locator-服务定位器)
  - [9. 选型速查表](#9-选型速查表)
  - [10. 扩展阅读](#10-扩展阅读)
    - [10.1 经典书籍](#101-经典书籍)
    - [10.2 进一步学习的现代模式](#102-进一步学习的现代模式)
    - [10.3 学习建议](#103-学习建议)
  - [附录：版本信息](#附录版本信息)

---

## 1. 项目概览

### 1.1 用途

本项目为 C++ 工程师提供一份**可运行、可对照、可扩展**的设计模式参考实现。与一般的设计模式书籍不同，本项目强调三件事：

1. **可运行**：每种模式（含其常用变体）都是一个独立 demo，通过 `cmake` 编译为单独的可执行文件；运行即可看到模式在真实代码中如何工作。
2. **可对照**：同一种模式的不同变体并列展示（如 Singleton 的饿汉/懒汉/双重检查/Meyers/CRTP），便于比较优劣，识别适用场景。
3. **可扩展**：每个子目录自带 `CMakeLists.txt`，新增 demo 只需添加一行 `add_executable`，整体构建不会受影响。

### 1.2 价值

- **学习价值**：对在校学生、新人工程师，本项目是一份"看代码即懂设计模式"的实战教材。
- **参考价值**：对资深工程师，本项目在遇到"该用什么模式"时提供经过验证的代码片段，可直接抽取关键骨架。
- **教学价值**：团队可作为培训材料统一代码风格与设计词汇。

### 1.3 覆盖范围

- **GoF 23 种经典模式**：100% 覆盖。
- **现代工程常用模式**：补充 Dependency Injection、Null Object、Object Pool、Repository、Event Bus、Service Locator 共 6 种。
- **变形总数**：50 个独立可执行 demo（包含 23 种主模式 + 27 种常用变体）。

---

## 2. 目录结构

```
DesignPatternStudy/
├── CMakeLists.txt                 # 根 CMake, 统一 C++17 标准与编译选项
├── README.md                      # 本文档
│
├── 5.1_SingletonPattern/              # 单例: 5 种实现
├── 5.2_FactoryPattern/                # 工厂: Simple / Method / Abstract
├── 5.3_BuilderPattern/                # 建造者: Classic / Fluent / Modern
├── 5.4_PrototypePattern/              # 原型: Shallow / Deep / Registry
│
├── 6.1_AdapterPattern/                # 适配器: Class / Object
├── 6.2_BridgePattern/                 # 桥接
├── 6.3_CompositePattern/              # 组合: Safety / Transparency
├── 6.4_DecoratorPattern/              # 装饰器
├── 6.5_FacadePattern/                 # 外观
├── 6.6_FlyweightPattern/              # 享元
├── 6.7_ProxyPattern/                  # 代理: Virtual / Protection / Remote / Smart
│
├── 7.1_ChainOfResponsibilityPattern/  # 责任链: Classic / Pipeline
├── 7.2_CommandPattern/                # 命令: Classic / Undo / Macro
├── 7.3_InterpreterPattern/            # 解释器
├── 7.4_IteratorPattern/               # 迭代器: External / Internal
├── 7.5_MediatorPattern/               # 中介者
├── 7.6_MementoPattern/                # 备忘录
├── 7.7_ObserverPattern/               # 观察者: Classic / Modern
├── 7.8_StatePattern/                  # 状态
├── 7.9_StrategyPattern/               # 策略: Classic / Modern
├── 7.10_TemplateMethodPattern/         # 模板方法
├── 7.11_VisitorPattern/                # 访问者: Classic / Acyclic
│
└── 8_ModernPatterns/                # 现代模式: DI / NullObject / ObjectPool /
                                   #            Repository / EventBus / ServiceLocator
```

每个子目录内：

```
PatternName/
├── CMakeLists.txt                 # 仅包含 add_executable(...)
├── <variant1>.cpp                 # 每个变体独立可执行, 自带 main()
├── <variant2>.cpp
└── ...
```

---

## 3. 编译与运行

### 3.1 环境

- CMake ≥ 3.16
- 支持 C++17 的编译器（GCC 7+ / Clang 5+ / MSVC 19.15+）
- 本项目在 GCC 11.4 下测试通过

### 3.2 构建

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

所有可执行文件输出到 [build/bin/](build/bin/) 目录。

### 3.3 运行某个 demo

```bash
./build/bin/singleton_meyers     # 运行 Meyers 单例演示
./build/bin/observer_modern      # 运行 signal/slot 风格的观察者
./build/bin/visitor_classic      # 运行经典访问者
```

### 3.4 批量运行

```bash
cd build/bin && for d in *; do echo "===== $d ====="; ./$d; done
```

---

## 4. 模式总览

| 类别 | 模式 | 变体数量 | 目录 |
|---|---|---|---|
| 创建型 | Singleton 单例 | 5 | `5.1_SingletonPattern/` |
| 创建型 | Factory Method 工厂方法 | 1 | `5.2_FactoryPattern/` |
| 创建型 | Abstract Factory 抽象工厂 | 1 | `5.2_FactoryPattern/` |
| 创建型 | Simple Factory 简单工厂 | 1 | `5.2_FactoryPattern/` |
| 创建型 | Builder 建造者 | 3 | `5.3_BuilderPattern/` |
| 创建型 | Prototype 原型 | 3 | `5.4_PrototypePattern/` |
| 结构型 | Adapter 适配器 | 2 | `6.1_AdapterPattern/` |
| 结构型 | Bridge 桥接 | 1 | `6.2_BridgePattern/` |
| 结构型 | Composite 组合 | 2 | `6.3_CompositePattern/` |
| 结构型 | Decorator 装饰器 | 1 | `6.4_DecoratorPattern/` |
| 结构型 | Facade 外观 | 1 | `6.5_FacadePattern/` |
| 结构型 | Flyweight 享元 | 1 | `6.6_FlyweightPattern/` |
| 结构型 | Proxy 代理 | 4 | `6.7_ProxyPattern/` |
| 行为型 | Chain of Responsibility 责任链 | 2 | `7.1_ChainOfResponsibilityPattern/` |
| 行为型 | Command 命令 | 3 | `7.2_CommandPattern/` |
| 行为型 | Interpreter 解释器 | 1 | `7.3_InterpreterPattern/` |
| 行为型 | Iterator 迭代器 | 2 | `7.4_IteratorPattern/` |
| 行为型 | Mediator 中介者 | 1 | `7.5_MediatorPattern/` |
| 行为型 | Memento 备忘录 | 1 | `7.6_MementoPattern/` |
| 行为型 | Observer 观察者 | 2 | `7.7_ObserverPattern/` |
| 行为型 | State 状态 | 1 | `7.8_StatePattern/` |
| 行为型 | Strategy 策略 | 2 | `7.9_StrategyPattern/` |
| 行为型 | Template Method 模板方法 | 1 | `7.10_TemplateMethodPattern/` |
| 行为型 | Visitor 访问者 | 2 | `7.11_VisitorPattern/` |
| 现代 | Dependency Injection 依赖注入 | 1 | `8_ModernPatterns/` |
| 现代 | Null Object 空对象 | 1 | `8_ModernPatterns/` |
| 现代 | Object Pool 对象池 | 1 | `8_ModernPatterns/` |
| 现代 | Repository 仓储 | 1 | `8_ModernPatterns/` |
| 现代 | Event Bus 事件总线 | 1 | `8_ModernPatterns/` |
| 现代 | Service Locator 服务定位器 | 1 | `8_ModernPatterns/` |

---

## 5. 创建型模式 (Creational)

创建型模式封装**对象创建机制**，将"如何创建"与"如何使用"解耦。

### 5.1 Singleton 单例模式

**模式定义**：保证一个类仅有一个实例，并提供该实例的全局访问点。

**核心解决问题**：
- 系统中某些资源（如配置、日志、线程池）只能或应该只有一份。
- 避免重复创建带来的资源浪费与状态不一致。

**实现要点**：
- 私有构造函数 + 静态 `getInstance()` 方法。
- 禁用拷贝与赋值（`= delete`）。
- 注意多线程安全：现代 C++ 推荐 **Meyers Singleton**（函数内 static 变量，C++11 起标准保证线程安全）。

**5 种变体对比**：

| 变体 | 文件 | 线程安全 | 内存 | 推荐度 |
|---|---|---|---|---|
| 饿汉式 Eager | `eager_singleton.cpp` | ✅（静态初始化） | 启动即占用 | ⭐⭐ |
| 懒汉式 Lazy | `lazy_singleton.cpp` | ❌ | 按需分配 | 仅教学 |
| 双重检查 DCL | `dcl_singleton.cpp` | ✅ | 按需分配 | ⭐⭐⭐ |
| Meyers | `meyers_singleton.cpp` | ✅ | 按需分配 | ⭐⭐⭐⭐⭐ **推荐** |
| CRTP 模板 | `crtp_singleton.cpp` | ✅ | 按需分配 | ⭐⭐⭐⭐ |

**适用场景**：
- 全局配置管理器（`AppConfig`）
- 日志器（`Logger`）
- 线程池、数据库连接池
- 缓存管理器
- 硬件抽象层单例（GPU、Camera 等）

**使用示例**：

```cpp
// Meyers Singleton —— 5 行实现一个线程安全的单例
class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;       // C++11 起线程安全
        return instance;
    }
    void log(const std::string& m) { /* ... */ }
private:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};

// 调用
Logger::getInstance().log("Hello");
```

> 📁 详细代码：[5.1_SingletonPattern/meyers_singleton.cpp](5.1_SingletonPattern/meyers_singleton.cpp)

---

### 5.2 Factory 工厂模式家族

**模式定义**：将对象的创建过程封装到工厂类/方法中，客户端通过参数或上下文获取所需产品，而无需直接 `new` 具体类。

**核心解决问题**：
- 客户端代码与具体产品类解耦。
- 集中管理创建逻辑，便于扩展。

**实现要点**：
- 简单工厂：用 `if/switch` 分发，不符合开闭原则但简单。
- 工厂方法：每个产品一个工厂类，符合开闭原则。
- 抽象工厂：创建"产品族"（一组相关对象），适合跨平台 UI、主题切换。

**3 种变体对比**：

| 变体 | 文件 | 适用规模 | 是否 GoF |
|---|---|---|---|
| 简单工厂 | `simple_factory.cpp` | 小型工具代码 | ❌ |
| 工厂方法 | `method_factory.cpp` | 中型项目 | ✅ |
| 抽象工厂 | `abstract_factory.cpp` | 跨平台/产品族 | ✅ |

**适用场景**：
- **简单工厂**：参数不多、几乎不会增加新类型的场景（如根据字符串创建 Shape）。
- **工厂方法**：日志库、序列化器、数据库驱动等"按需切换实现"的场景。
- **抽象工厂**：UI 主题切换（浅色/深色一套按钮+文本框）、跨 OS 渲染、跨数据库的 SQL 方言。

**使用示例（抽象工厂）**：

```cpp
// 客户端只依赖抽象
void renderUI(UIFactory& f) {
    f.createButton()->render();
    f.createTextBox()->render();
}

LightUIFactory light; renderUI(light);  // 浅色主题
DarkUIFactory  dark;  renderUI(dark);   // 深色主题
```

> 📁 详细代码：[5.2_FactoryPattern/abstract_factory.cpp](5.2_FactoryPattern/abstract_factory.cpp)

---

### 5.3 Builder 建造者模式

**模式定义**：将一个复杂对象的构建过程与其表示分离，使得同样的构建过程可以创建不同的表示。

**核心解决问题**：
- 构造函数参数过多（"telescoping constructor"反模式）。
- 构造过程存在多个步骤，且步骤顺序或组合可能变化。
- 希望构造过程可读、可选字段清晰。

**实现要点**：
- 经典 GoF：`Director` 持有构造算法骨架；`Builder` 子类实现具体步骤；最后 `getResult()` 产出。
- 流式 Builder：每个 setter 返回 `*this`，链式调用。
- 现代 C++ Builder：链式 + 显式 `build()` 校验字段。

**3 种变体对比**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Classic（GoF 经典） | `classic_builder.cpp` | 带 Director，固定流程 |
| Fluent（流式） | `fluent_builder.cpp` | 链式 API，顺序无关 |
| Modern（C++17 校验） | `modern_builder.cpp` | `build()` 内做参数校验 |

**适用场景**：
- 复杂配置对象（HTTP 请求、数据库连接串、游戏角色）。
- 多步骤构造过程（订单创建、SQL 查询构建）。
- `std::string`-like 的 `+=` 累积构造。

**使用示例**：

```cpp
auto req = HttpRequest()
    .url("https://api.example.com")
    .method("POST")
    .header("Content-Type", "application/json")
    .body(R"({"a":1})")
    .timeout(10);

// 或带校验的 Modern 风格
auto cfg = ConfigBuilder()
    .host("api.example.com")
    .port(443)
    .useTLS(true)
    .user("alice")
    .build();  // 这里会校验 host/port/user 等
```

> 📁 详细代码：[5.3_BuilderPattern/modern_builder.cpp](5.3_BuilderPattern/modern_builder.cpp)

---

### 5.4 Prototype 原型模式

**模式定义**：用原型实例指定创建对象的种类，并且通过拷贝（clone）这些原型创建新对象。

**核心解决问题**：
- 创建对象的成本高于"克隆"时（如需要查询数据库、读取大文件）。
- 运行时确定具体类（例如游戏中的敌兵种类、关卡）。
- 避免类的层次结构与工厂层次结构平行膨胀。

**实现要点**：
- 浅拷贝：编译器默认行为，共享指针资源（注意双重释放问题，使用 `shared_ptr` 解决）。
- 深拷贝：显式 `clone()`，重建所有内部资源。
- 原型注册表（Registry）：用 Map 保存原型，按 key 克隆。

**3 种变体对比**：

| 变体 | 文件 | 适用 |
|---|---|---|
| Shallow Copy | `shallow_copy.cpp` | 演示浅拷贝陷阱（资源共享） |
| Deep Copy | `deep_copy.cpp` | 安全克隆（生产环境推荐） |
| Registry | `registry_prototype.cpp` | 一族相似对象（游戏敌人、配置档） |

**适用场景**：
- 游戏中"由某怪物克隆出多个个体"（属性可能微调）。
- 配置系统：从配置档克隆多份用户工作区。
- 大对象缓存：避免重复构造。

> 📁 详细代码：[5.4_PrototypePattern/registry_prototype.cpp](5.4_PrototypePattern/registry_prototype.cpp)

---

### 5.5 Object Pool 对象池模式

**模式定义**：管理一组已创建好的对象，提供"借出"和"归还"操作，避免频繁 `new/delete`。

**核心解决问题**：
- 对象创建/销毁成本高（数据库连接、Socket、线程）。
- 高并发下需要限制同时存在的对象数量。

**实现要点**：
- 内部用 `queue` 维护空闲对象。
- `acquire()` 出队，`release()` 入队。
- 注意线程安全（生产环境需加锁，本 demo 仅为教学）。

**适用场景**：
- 数据库连接池（HikariCP、DBCP）。
- 线程池（`std::thread` 数量有限时复用）。
- Socket 连接池、WebSocket 池。

> 📁 详细代码：[8_ModernPatterns/object_pool.cpp](8_ModernPatterns/object_pool.cpp)

---

## 6. 结构型模式 (Structural)

结构型模式关注**类与对象的组合方式**，通过继承或组合形成更大的结构。

### 6.1 Adapter 适配器模式

**模式定义**：将一个类的接口转换成客户端希望的另一种接口，使原本因接口不兼容而无法一起工作的类可以协同工作。

**核心解决问题**：
- 接入第三方库/遗留系统，但接口与当前代码不匹配。
- 不修改既有代码的前提下，扩展其能力。

**实现要点**：
- **对象适配器（推荐）**：组合被适配者，遵循"合成复用原则"。
- **类适配器**：多继承被适配者和目标接口（C++ 特色）。不能适配子类，灵活性差。

**2 种变体对比**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Class Adapter | `class_adapter.cpp` | 多继承，零间接调用开销 |
| Object Adapter | `object_adapter.cpp` | 组合，更灵活，可适配子类 ⭐推荐 |

**适用场景**：
- 接入第三方 SDK，需要统一内部接口。
- 兼容旧 API 与新 API。
- 包装遗留代码（Wrapper 模式）。

> 📁 详细代码：[6.1_AdapterPattern/object_adapter.cpp](6.1_AdapterPattern/object_adapter.cpp)

---

### 6.2 Bridge 桥接模式

**模式定义**：将抽象部分与实现部分分离，使它们都可以独立变化。

**核心解决问题**：
- 类存在两个（或更多）独立变化的维度时，单纯继承会产生类爆炸（笛卡尔积）。
- 抽象和实现希望在运行时分别切换。

**实现要点**：
- 抽象类持有一个"实现"接口的指针/引用（桥）。
- 关键：**HAS-A 而非 IS-A**。
- 经典案例：形状 × 渲染器（OpenGL / Vulkan / Metal）、消息 × 渠道（邮件/短信/推送）。

**适用场景**：
- 跨平台图形渲染（形状抽象 + 不同图形 API）。
- 跨数据库驱动（SQL 抽象 + MySQL/PostgreSQL 实现）。
- UI 主题与控件解耦。

**使用示例**：

```cpp
Circle c1(std::make_unique<OpenGLRenderer>(),  1.0f, 2.0f, 0.5f);
Circle c2(std::make_unique<VulkanRenderer>(),  3.0f, 4.0f, 1.5f);
c1.draw();   // OpenGL: circle @(1,2) r=0.5
c2.draw();   // Vulkan: circle @(3,4) r=1.5
```

> 📁 详细代码：[6.2_BridgePattern/classic_bridge.cpp](6.2_BridgePattern/classic_bridge.cpp)

---

### 6.3 Composite 组合模式

**模式定义**：将对象组合成树形结构以表示"部分-整体"的层次结构，使客户端对单个对象和组合对象的使用具有一致性。

**核心解决问题**：
- 处理递归结构（文件系统、组织结构、UI 控件树、数学表达式）。
- 客户端希望对叶子和容器一视同仁。

**实现要点**：
- **安全式（Safety）**：叶子节点不暴露 `add/remove`，类型安全。
- **透明式（Transparency）**：所有节点统一接口（叶子提供空 `add/remove`），客户端简单。

**2 种变体对比**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Safety | `safety_composite.cpp` | 叶子不暴露管理方法，编译期类型安全 |
| Transparency | `transparency_composite.cpp` | 统一接口，客户端代码一致 |

**适用场景**：
- 文件系统（文件 vs 目录）。
- 公司组织架构（员工 vs 部门）。
- GUI 控件树（按钮 vs 容器）。
- 抽象语法树（AST）。

> 📁 详细代码：[6.3_CompositePattern/safety_composite.cpp](6.3_CompositePattern/safety_composite.cpp)

---

### 6.4 Decorator 装饰器模式

**模式定义**：动态地给一个对象添加一些额外的职责。就增加功能来说，装饰器模式比生成子类更为灵活。

**核心解决问题**：
- 不修改原类的情况下扩展行为。
- 多个扩展功能可自由组合（避免组合爆炸）。

**实现要点**：
- 装饰器与被装饰对象实现**同一接口**。
- 装饰器持有该接口的引用（组合），调用时在前后插入额外行为。
- 多个装饰器可链式嵌套（IO 流、Middleware 链）。

**适用场景**：
- IO 流（`BufferedInputStream(EncryptedInputStream(FileInputStream(...)))`）。
- HTTP Middleware（日志、鉴权、压缩链路）。
- GUI 控件装饰（带边框 + 阴影的按钮）。
- 多渠道通知（Email + SMS + WeChat 自由组合）。

**使用示例**：

```cpp
std::unique_ptr<Notifier> n =
    std::make_unique<SlackDecorator>(
        std::make_unique<WechatDecorator>(
            std::make_unique<SMSDecorator>(
                std::make_unique<BasicNotifier>())));
n->send("fire!");   // 依次走 Email -> SMS -> WeChat -> Slack
```

> 📁 详细代码：[6.4_DecoratorPattern/classic_decorator.cpp](6.4_DecoratorPattern/classic_decorator.cpp)

---

### 6.5 Facade 外观模式

**模式定义**：为子系统中的一组接口提供一个一致的高层接口，使得子系统更容易使用。

**核心解决问题**：
- 复杂子系统对外提供"简单入口"。
- 客户端与子系统解耦，分层。

**实现要点**：
- Facade 类持有多个子系统组件的引用。
- 对外暴露简洁方法，内部编排子系统调用。
- 客户端可以选择直接调用子系统（高级场景）或通过 Facade（常见场景）。

**适用场景**：
- 编译器（词法分析 + 语法分析 + 优化 + 汇编 → 单一 `compile()` 入口）。
- 订单系统（库存检查 + 支付 + 物流通知 → `placeOrder()`）。
- 启动类（`Computer::start()` 调度 CPU、内存、磁盘）。

> 📁 详细代码：[6.5_FacadePattern/classic_facade.cpp](6.5_FacadePattern/classic_facade.cpp)

---

### 6.6 Flyweight 享元模式

**模式定义**：运用共享技术有效地支持大量细粒度的对象。

**核心解决问题**：
- 系统中存在海量相似对象，内存占用过高。
- 大量对象的状态可分为"内部"（共享、不变）和"外部"（每个对象不同）两部分。

**实现要点**：
- 分离内部状态（intrinsic）与外部状态（extrinsic）。
- 用工厂管理共享对象（典型实现：Map + 引用计数）。
- 内部状态相同的对象只创建一次。

**适用场景**：
- 文本编辑器字符（每种字符一份共享 glyph）。
- 游戏地图的树、粒子、草丛。
- 棋盘游戏的所有棋子。
- 线程池中的任务对象。

> 📁 详细代码：[6.6_FlyweightPattern/classic_flyweight.cpp](6.6_FlyweightPattern/classic_flyweight.cpp)

---

### 6.7 Proxy 代理模式

**模式定义**：为其他对象提供一种代理以控制对这个对象的访问。

**核心解决问题**：
- 在不修改真实对象的前提下增加额外行为（延迟加载、权限、远程、引用计数）。

**4 种变体**：

| 变体 | 文件 | 用途 |
|---|---|---|
| Virtual | `virtual_proxy.cpp` | 延迟加载大对象 |
| Protection | `protection_proxy.cpp` | 访问控制（权限校验） |
| Remote | `remote_proxy.cpp` | 远程调用代理（RPC 模拟） |
| Smart | `smart_proxy.cpp` | 引用计数 + 访问计数 |

**适用场景**：
- 虚代理：大文件、图片、ORM 懒加载。
- 保护代理：权限校验、限流。
- 远程代理：gRPC、RPC 框架。
- 智能代理：智能指针、引用计数、AOP 拦截。

> 📁 详细代码：[6.7_ProxyPattern/virtual_proxy.cpp](6.7_ProxyPattern/virtual_proxy.cpp)

---

## 7. 行为型模式 (Behavioral)

行为型模式关注**对象间的通信与职责分配**。

### 7.1 Chain of Responsibility 责任链模式

**模式定义**：使多个对象都有机会处理请求，从而避免请求的发送者与接收者之间的耦合关系。将这些对象连成一条链，并沿着链传递该请求，直到有一个对象处理它为止。

**核心解决问题**：
- 多个对象都可能处理一个请求，具体由谁处理在运行时决定。
- 不想在客户端写大量 `if/else` 分发逻辑。

**2 种变体**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Classic | `classic_chain.cpp` | 每个 handler 决定是否处理，否则向下传递 |
| Pipeline | `pipeline_chain.cpp` | 每个 handler 必然处理，数据沿链累积/转换 |

**适用场景**：
- 审批流程（请假单沿 TeamLead → Manager → Director → CEO）。
- HTTP Middleware（日志 → 鉴权 → 限流 → 业务）。
- 异常处理链。
- 数据处理 pipeline（解码 → 解压 → 解密 → 解析）。

> 📁 详细代码：[7.1_ChainOfResponsibilityPattern/classic_chain.cpp](7.1_ChainOfResponsibilityPattern/classic_chain.cpp)

---

### 7.2 Command 命令模式

**模式定义**：将一个请求封装为一个对象，从而使你可用不同的请求对客户进行参数化；对请求排队或记录请求日志，以及支持可撤销的操作。

**核心解决问题**：
- 行为请求者与实现者解耦。
- 需要排队、撤销/重做、日志、宏命令等能力。

**3 种变体**：

| 变体 | 文件 | 能力 |
|---|---|---|
| Classic | `classic_command.cpp` | 基本解耦 |
| Undo/Redo | `undo_command.cpp` | 支持撤销重做栈 |
| Macro | `macro_command.cpp` | 组合多个命令 |

**适用场景**：
- 编辑器（撤销/重做：VSCode、Photoshop）。
- 任务队列（命令对象可序列化、异步执行）。
- 宏命令（一键"回家" = 关闭音响 + 启动扫地机器人 + 开灯）。
- 事务系统（Command 模式 + 数据库回滚）。

> 📁 详细代码：[7.2_CommandPattern/undo_command.cpp](7.2_CommandPattern/undo_command.cpp)

---

### 7.3 Interpreter 解释器模式

**模式定义**：给定一个语言，定义它的文法的一种表示，并定义一个解释器，这个解释器使用该表示来解释语言中的句子。

**核心解决问题**：
- 解释一种特定领域的简单语言（DSL）。
- 文法简单、效率要求不高时。

**实现要点**：
- `AbstractExpression`：解释接口。
- `TerminalExpression`：终结符（叶子）。
- `NonterminalExpression`：非终结符（递归组合）。

**适用场景**：
- SQL 解析、JSONPath、正则表达式引擎。
- 数学表达式求值、布尔表达式引擎。
- 业务规则引擎（条件表达式）。
- 自定义配置语法。

> 📁 详细代码：[7.3_InterpreterPattern/expression_interpreter.cpp](7.3_InterpreterPattern/expression_interpreter.cpp)

---

### 7.4 Iterator 迭代器模式

**模式定义**：提供一种方法顺序访问一个聚合对象中的各个元素，而又不需暴露该对象的内部表示。

**核心解决问题**：
- 统一不同容器（vector、list、map、树、图）的遍历方式。
- 支持多种遍历方式（前序、中序、反向）。
- 不暴露内部结构。

**2 种变体**：

| 变体 | 文件 | 特点 |
|---|---|---|
| External | `external_iterator.cpp` | 客户端控制遍历（STL 风格 `++/!=/*`） |
| Internal | `internal_iterator.cpp` | 容器自己遍历，回调通知（函数式风格） |

**适用场景**：
- 任意自定义容器的遍历。
- 编译器 AST 的访问（迭代器模式 + Visitor）。
- 链式函数式操作（`map/filter/forEach`）。

> 📁 详细代码：[7.4_IteratorPattern/external_iterator.cpp](7.4_IteratorPattern/external_iterator.cpp)

---

### 7.5 Mediator 中介者模式

**模式定义**：用一个中介对象来封装一系列的对象交互。中介者使各对象不需要显式地相互引用，从而使其耦合松散，而且可以独立地改变它们之间的交互。

**核心解决问题**：
- 多个对象之间存在多对多交互时，对象间耦合严重。
- 把交互逻辑集中到一个中介者，便于维护。

**适用场景**：
- GUI 对话框（控件之间的联动）。
- 聊天室、群组消息。
- 航空管制（飞机只与塔台交互）。
- 微服务编排（Orchestrator 模式）。

> 📁 详细代码：[7.5_MediatorPattern/classic_mediator.cpp](7.5_MediatorPattern/classic_mediator.cpp)

---

### 7.6 Memento 备忘录模式

**模式定义**：在不破坏封装性的前提下，捕获一个对象的内部状态，并在该对象之外保存这个状态。这样以后就可将该对象恢复到原先保存的状态。

**核心解决问题**：
- 需要保存/恢复对象状态。
- 不希望直接暴露对象内部状态（保持封装）。

**实现要点**：
- `Memento` 仅 `Originator` 可访问其内部数据（友元 + private）。
- `Caretaker` 仅持有 Memento，不修改其内容。
- 可配合 Command 模式实现 Undo/Redo。

**适用场景**：
- 编辑器 Undo/Redo。
- 数据库事务快照。
- 游戏存档。
- 浏览器前进/后退。

> 📁 详细代码：[7.6_MementoPattern/classic_memento.cpp](7.6_MementoPattern/classic_memento.cpp)

---

### 7.7 Observer 观察者模式

**模式定义**：定义对象间的一种一对多依赖关系，使得每当一个对象状态发生改变时，其相关依赖对象都得到通知并被自动更新。

**核心解决问题**：
- 一个对象状态变化需要通知多个其他对象。
- 解耦发布者与订阅者。

**2 种变体**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Classic | `classic_observer.cpp` | GoF 风格：Observer 接口 + Subject 管理列表 |
| Modern | `modern_observer.cpp` | Signal/Slot 风格（`std::function`） |

**适用场景**：
- 事件总线、MVC 视图更新。
- 消息推送、状态广播。
- GUI 事件系统、Node.js EventEmitter。
- 跨模块通信（不直接 import 的两模块解耦）。

> 📁 详细代码：[7.7_ObserverPattern/modern_observer.cpp](7.7_ObserverPattern/modern_observer.cpp)

---

### 7.8 State 状态模式

**模式定义**：允许一个对象在其内部状态改变时改变它的行为。对象看起来似乎修改了它的类。

**核心解决问题**：
- 对象行为随状态变化而变化，避免大量 `if/switch`。
- 状态转换规则封装到 State 子类中。

**适用场景**：
- TCP 连接状态机（CLOSED → LISTEN → SYN_SENT → ...）。
- 订单状态（待支付 → 已支付 → 已发货 → 已完成）。
- 文档编辑器状态（编辑、只读、预览）。
- 游戏角色状态（站立、行走、攻击、受击）。

> 📁 详细代码：[7.8_StatePattern/classic_state.cpp](7.8_StatePattern/classic_state.cpp)

---

### 7.9 Strategy 策略模式

**模式定义**：定义一系列的算法，把它们一个个封装起来，并且使它们可相互替换。本模式使得算法可独立于使用它的客户而变化。

**核心解决问题**：
- 多种算法可以互换（如多种排序、压缩、加密）。
- 避免硬编码算法到调用方。

**2 种变体**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Classic | `classic_strategy.cpp` | 抽象基类 + 多种实现类 |
| Modern | `modern_strategy.cpp` | `std::function`/lambda 直接传入 |

**适用场景**：
- 排序策略选择（数据量小时用冒泡，大时用快排）。
- 支付方式选择（支付宝、微信、信用卡）。
- 压缩算法、加密算法切换。
- 路径规划算法（Dijkstra / A* / BFS）。

> 📁 详细代码：[7.9_StrategyPattern/modern_strategy.cpp](7.9_StrategyPattern/modern_strategy.cpp)

---

### 7.10 Template Method 模板方法模式

**模式定义**：定义一个操作中的算法的骨架，而将一些步骤延迟到子类中。模板方法使得子类可以不改变一个算法的结构即可重定义该算法的某些特定步骤。

**核心解决问题**：
- 算法骨架稳定，但某些步骤可由子类定制。
- 框架/生命周期管理（HTTP 框架的 `doGet/doPost`）。

**实现要点**：
- 基类定义 `template method`（不可被 override，通常 `final`）。
- 步骤方法可设为 `virtual`/`pure virtual`。
- 注意好莱坞原则：Don't call us, we'll call you.

**适用场景**：
- 框架设计（Spring、Servlet、Qt 事件循环）。
- 数据处理流水线（读取 → 解析 → 转换 → 写入，子类决定每步细节）。
- 单元测试的 `setUp` / `tearDown`。

> 📁 详细代码：[7.10_TemplateMethodPattern/classic_template.cpp](7.10_TemplateMethodPattern/classic_template.cpp)

---

### 7.11 Visitor 访问者模式

**模式定义**：表示一个作用于某对象结构中的各元素的操作。它使你可以在不改变各元素的类的前提下定义作用于这些元素的新操作。

**核心解决问题**：
- 需要对复杂对象结构（如 AST）施加多种操作。
- 操作的种类可能频繁变化，但元素类型稳定。

**2 种变体**：

| 变体 | 文件 | 特点 |
|---|---|---|
| Classic | `classic_visitor.cpp` | 双重分派，循环依赖（基类需知道所有子类） |
| Acyclic | `acyclic_visitor.cpp` | 非循环，新增 Element 不破坏既有 Visitor |

**适用场景**：
- 编译器 AST：求值、类型检查、代码生成、IR 转换。
- XML/JSON 解析后的 DOM 树。
- 多种序列化器（JSON / XML / YAML）。
- 静态分析工具。

> 📁 详细代码：[7.11_VisitorPattern/classic_visitor.cpp](7.11_VisitorPattern/classic_visitor.cpp)

---

## 8. 现代/工程模式

这些模式不在 GoF 23 中，但在现代 C++ 工程实践中被广泛使用。

### 8.1 Dependency Injection 依赖注入

**模式定义**：将依赖从对象内部创建转为由外部注入。

**核心解决问题**：
- 解耦组件，便于单元测试（注入 mock）。
- 替换实现无需修改业务代码。

**使用示例**：

```cpp
// 接口
class IMessageService { virtual void send(const std::string&) = 0; };
class EmailService : public IMessageService { /* ... */ };
class SmsService   : public IMessageService { /* ... */ };

// 客户端通过构造注入
class Notification {
    explicit Notification(std::unique_ptr<IMessageService> s) : svc_(std::move(s)) {}
    void notify(const std::string& m) { svc_->send(m); }
};
```

> 📁 详细代码：[8_ModernPatterns/dependency_injection.cpp](8_ModernPatterns/dependency_injection.cpp)

---

### 8.2 Null Object 空对象

**模式定义**：用一个"什么都不做"的对象代替 `null`，消除客户端的判空逻辑。

**适用场景**：
- 日志器、回调、默认策略。
- 需要可选依赖时（提供 no-op 实现）。

> 📁 详细代码：[8_ModernPatterns/null_object.cpp](8_ModernPatterns/null_object.cpp)

---

### 8.3 Object Pool 对象池

详见 [5.5](#55-object-pool-对象池模式)。在 [8_ModernPatterns/object_pool.cpp](8_ModernPatterns/object_pool.cpp) 中有独立实现，可与 [5.5](#) 的"创建型"角度对照学习。

---

### 8.4 Repository 仓储模式

**模式定义**：抽象数据访问层，将领域模型与底层持久化机制解耦。

**适用场景**：
- DDD（领域驱动设计）中聚合根的持久化。
- 单元测试时用 InMemoryRepository 替代真实数据库。

> 📁 详细代码：[8_ModernPatterns/repository.cpp](8_ModernPatterns/repository.cpp)

---

### 8.5 Event Bus 事件总线

**模式定义**：进程内全局事件分发器，按 topic 路由消息。

**核心解决问题**：
- 跨模块通信，模块之间不直接 import。
- 插件系统中第三方代码可订阅/发布事件。

> 📁 详细代码：[8_ModernPatterns/event_bus.cpp](8_ModernPatterns/event_bus.cpp)

---

### 8.6 Service Locator 服务定位器

**模式定义**：将"获取服务"集中到一个全局注册表，客户端按名称查询。

**与 DI 的对比**：
- **DI**：依赖由外部显式注入，测试友好，推荐。
- **Service Locator**：客户端主动查询，简单但隐藏依赖关系，应慎用。

> 📁 详细代码：[8_ModernPatterns/service_locator.cpp](8_ModernPatterns/service_locator.cpp)

---

## 9. 选型速查表

| 业务诉求 | 推荐模式 |
|---|---|
| 全局唯一实例（配置、日志） | Singleton（Meyers 风格） |
| 复杂对象构造，参数多/可选 | Builder（流式或 Modern） |
| 运行时决定具体类 | Factory Method |
| 跨平台 / 主题切换 | Abstract Factory |
| 高成本对象克隆 | Prototype |
| 接入第三方 / 旧 API | Adapter（对象适配器） |
| 两个独立变化维度 | Bridge |
| 树形结构 | Composite |
| 动态给对象加功能 | Decorator |
| 子系统入口简化 | Facade |
| 海量相似对象 | Flyweight |
| 延迟加载 / 权限 / RPC | Proxy |
| 请求可能由多对象处理 | Chain of Responsibility |
| Undo/Redo、宏命令 | Command + Memento |
| 自定义 DSL 解析 | Interpreter |
| 多种遍历方式 | Iterator |
| 多对多交互 | Mediator |
| 一对多状态通知 | Observer |
| 行为随状态变化 | State |
| 多种算法可切换 | Strategy |
| 算法骨架稳定，步骤可变 | Template Method |
| 对 AST 施加多种操作 | Visitor |
| 解耦组件便于测试 | Dependency Injection |
| 跨模块通信 | Event Bus |
| 数据访问层解耦 | Repository |

---

## 10. 扩展阅读

### 10.1 经典书籍

- 《Design Patterns: Elements of Reusable Object-Oriented Software》（GoF）— 模式起源
- 《Effective C++》《Modern Effective C++》— Scott Meyers
- 《Head First Design Patterns》— 入门友好

### 10.2 进一步学习的现代模式

本项目未覆盖，但工程中常见的模式还有：

- **Specification 规格模式**：业务规则组合
- **Lazy Loading 懒加载模式**：与 Proxy 虚代理类似
- **Producer-Consumer 生产者-消费者**：配合消息队列
- **Circuit Breaker 熔断器**：微服务稳定性
- **Saga 长事务模式**：分布式事务
- **CQRS**：读写分离架构

### 10.3 学习建议

1. **先跑起来**：把每个 demo 都运行一遍，观察输入输出。
2. **改写 demo**：把其中的 `Circle/Rect` 换成自己业务里的概念（如 `Order/Item`），看是否依然成立。
3. **对比阅读**：重点关注同模式不同变体（如 5 种 Singleton），理解 trade-off。
4. **结合项目**：在自己当前项目里找一处"代码发臭"的地方（大量 if/else、类爆炸、状态硬编码），看看哪个模式能解决问题。

---

## 附录：版本信息

- C++ 标准：C++17
- 编译器：GCC 11.4 / Clang 5+ / MSVC 19.15+
- CMake：3.16+
- 测试：50 个 demo 全部编译通过、运行通过