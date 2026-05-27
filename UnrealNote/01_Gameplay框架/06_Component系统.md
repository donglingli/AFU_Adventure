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

### 3.1 构造函数中创建（默认子对象）

```cpp
AMyCharacter::AMyCharacter()
{
    // 创建默认子对象 - 与 Actor 同生同死
    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
    
    // Scene Component 可以设置附着
    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(RootComponent);
    
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(CameraArm);
}
```

### 3.2 运行时动态创建

```cpp
void AMyActor::AddAbility()
{
    UMyAbilityComponent* AbilityComp = NewObject<UMyAbilityComponent>(this);
    AbilityComp->RegisterComponent(); // 必须手动注册！
    // 如果是 SceneComponent，还需要 AttachToComponent
}
```

## 四、自定义 Component 示例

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

## 五、Component 通信模式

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

## 六、自测问题

- [ ] `CreateDefaultSubobject` 和 `NewObject` + `RegisterComponent` 的区别？
- [ ] 为什么 HealthComponent 用 ActorComponent 而不是 SceneComponent？
- [ ] Component 之间如何通信？（提示：通过 Owner Actor 中转？还是直接引用？）
- [ ] 如果一个 Component 需要网络复制，需要做什么设置？

---

*上一篇 ← [05_PlayerState](./05_PlayerState.md)*
*下一篇 → [07_Subsystem](./07_Subsystem.md)*
