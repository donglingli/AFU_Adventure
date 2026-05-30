# Component 系统

## 概述

UE 的 Actor-Component 模型是其**最核心的架构模式**：

> Actor 是"实体"，Component 是"能力模块"

这是**组合优于继承**思想的典型实现。

---

## 一、Component 继承层级

```
UActorComponent (纯逻辑组件，无空间信息)
  │
  ├── 例：UHealthComponent (自定义血量)
  ├── 例：UInventoryComponent (背包)
  ├── 例：UAbilitySystemComponent (GAS)
  │
  └── USceneComponent (有 Transform，可形成父子层级)
        │
        ├── 例：USpringArmComponent (弹簧臂)
        ├── 例：UCameraComponent (摄像机)
        ├── 例：UAudioComponent (音频)
        │
        └── UPrimitiveComponent (可渲染 + 可碰撞)
              ├── UStaticMeshComponent
              ├── USkeletalMeshComponent
              ├── UShapeComponent (Box/Sphere/Capsule)
              └── UNiagaraComponent
```

### 核心区别

| 对比项 | UActorComponent | USceneComponent |
|--------|-----------------|-----------------|
| Transform | ❌ 没有 | ✅ 有位置/旋转/缩放 |
| 父子层级附着 | ❌ 不支持 SetupAttachment | ✅ 支持 |
| 使用场景 | 纯逻辑（血量、背包、能力） | 需要空间属性（摄像机、Mesh、特效） |

## 二、何时用 Component vs 子 Actor vs 继承？

| 方式 | 适用场景 | 例子 |
|------|----------|------|
| **Component** | 给 Actor 添加"能力" | 血量、背包、技能 |
| **子 Actor** | 需要独立生命周期的附属实体 | 可拾取/脱落的武器 |
| **继承** | "是一个"关系 | Character IS A Pawn |

### 判断流程：
```
这个功能是"这个 Actor 的一个方面"吗？
  ├── 是 → 用 Component
  └── 否 → 这个功能需要独立存在吗？
              ├── 是 → 用子 Actor（ChildActor 或手动 Spawn）
              └── 否 → 考虑继承或接口
```

## 三、创建 Component 的方式

### 3.1 构造函数中创建（默认子对象）— 静态创建

```cpp
AMyCharacter::AMyCharacter()
{
    // 创建默认子对象 - 与 Actor 同生同死
    // 会成为 CDO 的一部分，在蓝图编辑器 Components 面板可见
    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
    
    // Scene Component 可以设置附着
    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(RootComponent);
    
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(CameraArm);
}
```

**特点**：
- 只能在构造函数中调用
- 创建的组件成为 **CDO（Class Default Object）的一部分**
- 在蓝图编辑器 Components 面板中**可见可编辑**
- 随 Actor 类自动序列化、自动注册

### 3.2 运行时动态创建

```cpp
void AMyActor::AddAbility()
{
    UMyAbilityComponent* AbilityComp = NewObject<UMyAbilityComponent>(this);
    AbilityComp->RegisterComponent(); // ⚠️ 必须手动注册！
    // 如果是 SceneComponent，还需要 AttachToComponent
}
```

**特点**：
- 可在任何时机（BeginPlay、事件触发等）调用
- **不会出现在蓝图编辑器 Components 面板中**
- 必须手动调用 `RegisterComponent()`，否则组件处于"幽灵状态"
- 网络同步需要额外设置 `SetIsReplicated(true)`

### ⚠️ 忘记 RegisterComponent 的后果

组件对象本身会创建成功（内存中存在），但**不会参与游戏世界**：
- ❌ 不会 Tick
- ❌ 不会渲染（如果是 Mesh）
- ❌ 不会产生碰撞
- ❌ 不会触发 BeginPlay
- 相当于一个"幽灵组件"——存在于内存但对游戏世界完全不可见

## 四、Component 生命周期

### 4.1 完整生命周期流程

```
Actor 构造函数
  └─→ CreateDefaultSubobject() → 组件对象诞生

Actor 被 Spawn 到世界
  └─→ Component::RegisterComponent()    ← 组件注册到世界
        └─→ Component::InitializeComponent()  ← 初始化

Actor 的 DispatchBeginPlay()
  └─→ Component::BeginPlay()            ← ⭐ 组件先 BeginPlay！
        └─→ Actor::BeginPlay()           ← Actor 后 BeginPlay！

每帧：
  └─→ Component::TickComponent()

销毁：
  └─→ Component::EndPlay()
        └─→ Component::UninitializeComponent()
              └─→ Component::DestroyComponent()
```

### 4.2 ⚠️ 关键时序：Component BeginPlay 先于 Actor BeginPlay

```
[LifecycleTestActor_0] PostInitializeComponents
[LifecycleTestComponent_0] InitializeComponent
[LifecycleTestComponent_0] BeginPlay          ← 组件先！
[LifecycleTestActor_0] BeginPlay              ← Actor 后！
```

**源码层面**（`AActor::DispatchBeginPlay()`）：
```cpp
void AActor::DispatchBeginPlay()
{
    // 第一步：先让所有已注册组件 BeginPlay
    for (UActorComponent* Component : GetComponents())
    {
        if (Component->IsRegistered() && !Component->HasBegunPlay())
        {
            Component->BeginPlay();  // ← 组件先！
        }
    }
    // 第二步：Actor 自己 BeginPlay
    BeginPlay();  // ← Actor 后！
}
```

**设计逻辑**：Actor 的 BeginPlay 中经常需要依赖组件已经准备就绪。

**实际影响**：

| 场景 | 是否安全 |
|------|----------|
| Actor::BeginPlay 中访问组件 | ✅ 安全，组件已 BeginPlay 完毕 |
| Component::BeginPlay 中调用 GetOwner() | ✅ 安全，Owner 已存在 |
| Component::BeginPlay 中假设 Actor::BeginPlay 已执行 | ⚠️ 不安全！Actor 的 BeginPlay 还没执行 |

## 五、自定义 Component 示例

```cpp
// HealthComponent.h
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UHealthComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UHealthComponent();
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated)
    float MaxHealth = 100.f;
    
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentHealth)
    float CurrentHealth;
    
    // 委托：血量变化时通知外部
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnHealthChanged, 
        UHealthComponent*, Comp, float, OldHealth, float, NewHealth, AActor*, Instigator);
    
    UPROPERTY(BlueprintAssignable)
    FOnHealthChanged OnHealthChanged;
    
    UFUNCTION(BlueprintCallable)
    void TakeDamage(float DamageAmount, AActor* DamageInstigator);

private:
    UFUNCTION()
    void OnRep_CurrentHealth();
};
```

> 💡 **你的体力系统**就是典型的 Component 场景！可以设计为 `UStaminaComponent`，与角色解耦。

## 六、Component 网络同步

### 6.1 属性复制

Component 的属性复制和 Actor 完全一样，使用 `GetLifetimeReplicatedProps`：

```cpp
void UHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UHealthComponent, MaxHealth);
    DOREPLIFETIME(UHealthComponent, CurrentHealth);
}
```

### 6.2 动态创建的 Component 网络复制

动态创建的 Component **默认不复制给客户端**！需要额外设置：

```cpp
UMyComponent* Comp = NewObject<UMyComponent>(this);
Comp->SetIsReplicated(true);   // ⚠️ 必须设置！否则客户端看不到
Comp->RegisterComponent();
```

> 注意 API 拼写：`SetIsReplicated(true)`（有 d）

### 6.3 Component 的 RPC

组件本身可以声明 RPC 函数，但**走的是 Owner Actor 的网络通道**：

```cpp
// 在组件中声明 RPC
UFUNCTION(Server, Reliable)
void Server_RequestHeal();

// 实现
void UHealthComponent::Server_RequestHeal_Implementation()
{
    CurrentHealth = FMath::Min(CurrentHealth + 20.f, MaxHealth);
}
```

**关键点**：如果 Owner Actor 的网络连接断了（Owner 链不完整），组件的 RPC 也会失败。

## 七、Component 通信模式

```
┌───────────────┐     委托/事件      ┌───────────────┐
│  HealthComp   │────────────────►│    HUD/UI     │
│  (血量变化时广播)│                   │  (监听并刷新) │
└───────────────┘                   └───────────────┘

┌───────────────┐     接口调用       ┌───────────────┐
│   AI 系统     │────────────────►│  HealthComp   │
│  (查询血量)    │  GetHealth()     │               │
└───────────────┘                   └───────────────┘
```

### 通信方式对比

| 方式 | 耦合度 | 适用场景 |
|------|--------|----------|
| 委托广播 | 低（推荐） | 组件通知外部（血量变化→UI刷新） |
| 通过 Owner 中转 | 中 | 组件 A 需要访问组件 B |
| 直接引用 | 高（不推荐） | 紧密关联的组件对（谨慎使用） |
| 接口 | 低 | 不依赖具体类型的通用查询 |

## 八、自测问题

- [x] `CreateDefaultSubobject` 和 `NewObject` + `RegisterComponent` 的区别？
  - 前者静态创建（构造函数），成为CDO一部分，蓝图面板可见；后者运行时动态创建，需手动注册
- [x] 为什么 HealthComponent 用 ActorComponent 而不是 SceneComponent？
  - 血量是纯逻辑数据，不需要Transform/空间信息
- [x] 忘记调用 RegisterComponent 会怎样？
  - 组件变成"幽灵"——内存中存在但不Tick、不渲染、不碰撞、不BeginPlay
- [x] 动态创建的 Component 客户端看不到怎么办？
  - 调用 `SetIsReplicated(true)` 启用网络复制
- [x] Component 的 RPC 走谁的网络通道？
  - 走 Owner Actor 的网络通道，Owner链断了RPC也失败
- [x] Component 和 Actor 的 BeginPlay 谁先执行？
  - **Component 先执行**！Actor 的 BeginPlay 中可以安全使用组件

---

*上一篇 ← [05_PlayerState](./05_PlayerState.md)*
*下一篇 → [07_Subsystem](./07_Subsystem.md)*
