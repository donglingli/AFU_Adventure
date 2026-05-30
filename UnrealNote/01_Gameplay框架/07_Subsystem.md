# Subsystem 系统

## 概述

Subsystem 是 UE4.22+ 引入的**官方单例管理方案**。它解决了"全局管理器放哪里"的经典问题。

> 传统方案：自建单例、挂在 GameInstance 上、用全局静态变量...
> UE 方案：**Subsystem**——生命周期自动管理，无需手动创建/销毁。

---

## 一、四种 Subsystem

| 类型 | 生命周期 | 典型用途 | 获取方式 |
|------|----------|----------|----------|
| **UGameInstanceSubsystem** | 整个游戏进程 | 存档系统、网络管理 | `GameInstance->GetSubsystem<T>()` |
| **UWorldSubsystem** | 当前 World 存在期间 | 任务管理、场景数据 | `World->GetSubsystem<T>()` |
| **ULocalPlayerSubsystem** | LocalPlayer 存在期间 | 本地 UI 管理、输入处理 | `LocalPlayer->GetSubsystem<T>()` |
| **UEngineSubsystem** | 引擎启动到关闭 | 编辑器工具、底层服务 | `GEngine->GetSubsystem<T>()` |

### 生命周期示意：

```
引擎启动 ─────────────────────────────────────────── 引擎关闭
│  EngineSubsystem                                          │
│                                                           │
│  游戏启动 ─────────────────────────────── 游戏退出        │
│  │  GameInstanceSubsystem                        │        │
│  │                                               │        │
│  │  进入关卡 ──────────── 离开关卡               │        │
│  │  │  WorldSubsystem           │                │        │
│  │  │                           │                │        │
│  │  │  LocalPlayerSubsystem（跟随 LocalPlayer）  │        │
│  │  └──────────────────────────┘                 │        │
│  └───────────────────────────────────────────────┘        │
└───────────────────────────────────────────────────────────┘
```

## 二、为什么用 Subsystem 而不是自建单例？

| 自建单例 | Subsystem |
|---------|-----------|
| 需要手动管理生命周期 | 自动创建/销毁 |
| 容易泄漏 | 跟随 Outer 对象生命周期 |
| 不与 UE 反射系统集成 | 完整支持 UPROPERTY/UFUNCTION |
| 不支持蓝图 | 可暴露给蓝图 |
| 多世界/PIE 可能出问题 | 天然支持多世界 |

## 三、创建自定义 Subsystem

```cpp
// MyQuestSubsystem.h - 任务管理系统（跟随 World）
UCLASS()
class UMyQuestSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    // 初始化（World 准备好后调用）
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    
    // 清理
    virtual void Deinitialize() override;
    
    // 是否应该创建（可以条件创建）
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
    
    UFUNCTION(BlueprintCallable)
    void AcceptQuest(int32 QuestId);
    
    UFUNCTION(BlueprintCallable)
    bool IsQuestComplete(int32 QuestId) const;

private:
    TMap<int32, FQuestData> ActiveQuests;
};
```

### 使用方式：

```cpp
// 在任何能访问 World 的地方
UMyQuestSubsystem* QuestSys = GetWorld()->GetSubsystem<UMyQuestSubsystem>();
QuestSys->AcceptQuest(1001);
```

## 四、与你项目的关联

| 你做过的系统 | 适合用哪种 Subsystem？ | 理由 |
|-------------|----------------------|------|
| 商店系统 | WorldSubsystem 或 GameInstanceSubsystem | 取决于商店数据是否跨关卡 |
| 帕鲁终端 | WorldSubsystem | 终端与当前世界绑定 |
| 体力系统 | 不适合 Subsystem | 应该用 Component（属于单个角色） |

### 判断标准：
```
这个系统属于"单个 Actor"吗？
  ├── 是 → Component
  └── 否 → 这个系统需要全局访问吗？
              ├── 是 → Subsystem
              │     ├── 跨关卡？→ GameInstanceSubsystem
              │     └── 仅当前世界？→ WorldSubsystem
              └── 否 → 普通类或 Actor
```

## 五、网络同步与 Subsystem

### 核心认知：Subsystem 本身不参与网络复制

```
┌─────────────────────────────────────────────────────────────┐
│  Subsystem 不是 Actor，没有 Replicated 属性               │
│  它只是"本地逻辑管理器"                                     │
│  要同步数据，必须借助 Actor（GameState、PlayerState 等）      │
└─────────────────────────────────────────────────────────────┘
```

### 正确的数据流模式：

```
[Server]
Subsystem（逻辑处理）→ 写入 GameState/Actor → 属性复制到客户端

[Client]
GameState RepNotify → 客户端 Subsystem 读取/缓存 → 刷新 UI
```

### DS 场景下各端是否需要 Subsystem？

| Subsystem | 服务器 | 客户端 | 原因 |
|-----------|--------|--------|------|
| 任务系统 | ✅ 管理权威数据 | ✅ 读取/显示任务UI | 两端都需要，但职责不同 |
| 音频管理 | ❌ DS 不需要声音 | ✅ 只在客户端 | 专服没有声卡 |
| 反作弊系统 | ✅ 只在服务器 | ❌ | 客户端不应知道反作弊逻辑 |
| 道具配置管理 | ✅ 需要查表 | ✅ 需要查表显示 | 两边都需要 |
| 输入映射管理 | ❌ DS 无输入 | ✅ 只在客户端 | 专服没有玩家输入 |
| AI管理器 | ✅ 只在服务器 | ❌ | AI决策只在服务器跑 |

### 关键结论：

> **Subsystem 默认在所有端都创建。只有明确知道某一端不需要时，才用 `ShouldCreateSubsystem` 限制。**

- **只在服务器**：权威逻辑（反作弊、AI 决策、匹配）
- **只在客户端**：表现层逻辑（音频、输入、特效管理）
- **两端都有**：大部分游戏业务系统（任务、道具、对话等），只是各端处理的逻辑不同

### 双端 Subsystem 内部分流模式：

```cpp
void UQuestSubsystem::CompleteQuest(int32 QuestID)
{
    if (GetWorld()->GetNetMode() < NM_Client)  // Server 或 ListenServer
    {
        // 服务器：修改权威数据，写入 GameState
        AuthoritativeCompleteQuest(QuestID);
    }
    else
    {
        // 客户端：发送请求给服务器（通过 PlayerController RPC）
        RequestCompleteQuest(QuestID);
    }
}
```

### 条件创建示例：

```cpp
bool UAudioSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
    UWorld* World = Cast<UWorld>(Outer);
    if (!World) return false;
    // 专用服务器不需要音频系统
    return World->GetNetMode() != NM_DedicatedServer;
}
```

## 六、初始化时序

```
Subsystem::Initialize()  →  Actor Spawn  →  Actor::BeginPlay()
```

- 在 Actor::BeginPlay() 中可以安全访问 Subsystem
- 如果 Subsystem 之间有依赖，在 `Initialize` 中通过 `Collection.InitializeDependency<UOtherSubsystem>()` 声明

## 七、自测问题（已完成）

- [x] WorldSubsystem 在关卡切换时会怎样？→ Deinitialize 销毁，新关卡重新 Initialize 创建
- [x] 如果一个 Subsystem 依赖另一个 Subsystem 的初始化，怎么处理？→ `Collection.InitializeDependency<T>()`
- [x] DS 场景下，Subsystem 在服务器和客户端各存在哪些？→ 取决于职责，用 ShouldCreateSubsystem 按 NetMode 控制
- [x] 为什么体力系统不适合用 Subsystem？→ 体力属于单个角色的数据，应该用 Component 或 AttributeSet

---

*上一篇 ← [06_Component系统](./06_Component系统.md)*
*下一篇 → [08_实战练习](./08_实战练习.md)*
