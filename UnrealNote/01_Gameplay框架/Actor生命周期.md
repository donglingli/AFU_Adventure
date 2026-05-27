# Actor 生命周期详解

## 🔄 完整生命周期顺序

```
┌─────────────────────────────────────────────────────────────────┐
│  引擎启动 / 编辑器加载蓝图                                        │
│  ↓                                                               │
│  Constructor (CDO - Class Default Object)                        │
│  ※ 仅设置默认值，不能访问World/其他Actor                          │
│  ※ 在编辑器中也会调用（创建CDO时）                                │
├─────────────────────────────────────────────────────────────────┤
│  运行游戏 → Spawn Actor                                          │
│  ↓                                                               │
│  PostInitializeComponents()                                      │
│  ※ 所有组件已创建并注册完毕                                       │
│  ※ 可以安全地访问/配置组件                                        │
│  ↓                                                               │
│  BeginPlay()                                                     │
│  ※ 游戏正式开始                                                  │
│  ※ 可以安全地访问World中的其他Actor                               │
│  ※ 所有初始化逻辑应放在这里                                       │
│  ↓                                                               │
│  Tick(DeltaTime)  ← 每帧循环调用                                 │
│  ↓                                                               │
│  EndPlay(Reason)                                                 │
│  ※ Actor即将被销毁或关卡即将切换                                  │
│  ※ 清理逻辑放在这里                                              │
│  ↓                                                               │
│  Destructor / GC回收                                             │
└─────────────────────────────────────────────────────────────────┘
```

## 🎯 各函数的职责

| 函数 | 何时调用 | 适合做什么 | 不能做什么 |
|------|---------|-----------|-----------|
| **Constructor** | CDO创建时、Spawn时 | 设置默认值、CreateDefaultSubobject | 访问World、其他Actor、GetOwner |
| **PostInitializeComponents** | 组件注册后 | 组件间的依赖配置 | 假设其他Actor已存在 |
| **BeginPlay** | 游戏开始时 | 初始化游戏逻辑、查找其他Actor | 过重的计算（会阻塞加载） |
| **Tick** | 每帧 | 持续更新逻辑 | 重型计算（影响帧率） |
| **EndPlay** | 销毁/切换时 | 资源清理、解绑事件 | 假设其他Actor还存在 |

## 🔑 关键概念：CDO（Class Default Object）

- 每个 UClass 都有一个 CDO，是该类的"模板实例"
- Constructor 会被调用**至少两次**：一次为 CDO，一次为实际实例
- CDO 中 `HasAnyFlags(RF_ClassDefaultObject)` 返回 true
- **蓝图子类也会创建自己的 CDO**

## ⚠️ 常见陷阱

1. **在 Constructor 中访问 World** → 崩溃！CDO 不在任何 World 中
2. **在 Constructor 中用 `new` 创建 UObject** → 用 `CreateDefaultSubobject` 代替
3. **忘记调用 `Super::BeginPlay()`** → 父类初始化逻辑被跳过
4. **EndPlay 中访问已销毁的 Actor** → 可能悬垂指针

## 📋 验证实验

在 `AAFU_AdventureCharacter`、`AAFU_AdventureGameMode`、`AAFU_AdventurePlayerController` 中添加了生命周期日志。

### 实际观察到的 Character 日志（PIE 模式）：

```
[Lifecycle] BP_ThirdPersonCharacter_C::Constructor called (CDO: NO)       ← Spawn实例时
[Lifecycle] BP_ThirdPersonCharacter_C_0::PostInitializeComponents called
[Lifecycle] BP_ThirdPersonCharacter_C_0::BeginPlay called
[Lifecycle] BP_ThirdPersonCharacter_C_0::Tick called (first frame, DeltaTime=0.0173)
```

> **注意**：CDO 的 Constructor 调用发生在编辑器加载蓝图类时（更早），PIE 时看到的 Constructor 是实际实例化，所以 CDO: NO 是正确的。

### 预期完整框架初始化顺序（GameMode → Controller → Character）：

```
[Lifecycle] BP_ThirdPersonGameMode_C::Constructor
[Lifecycle] BP_ThirdPersonGameMode_C_0::PostInitializeComponents
[Lifecycle] PlayerController::PostInitializeComponents
[Lifecycle] BP_ThirdPersonCharacter_C::Constructor
[Lifecycle] BP_ThirdPersonCharacter_C_0::PostInitializeComponents
[Lifecycle] BP_ThirdPersonGameMode_C_0::BeginPlay
[Lifecycle] PlayerController::BeginPlay
[Lifecycle] BP_ThirdPersonCharacter_C_0::BeginPlay
[Lifecycle] BP_ThirdPersonCharacter_C_0::Tick (first frame)
```

## 🔗 与 Character 特有的生命周期

Character 在基础 Actor 生命周期之上，还有：

```
SetupPlayerInputComponent()  ← Possess 之后调用，绑定输入
PossessedBy(Controller)      ← 被 Controller 控制时
UnPossessed()                ← 失去控制时
```

**调用顺序**：
```
Constructor → PostInitializeComponents → PossessedBy → SetupPlayerInputComponent → BeginPlay → Tick...
```
