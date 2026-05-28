# Controller 与 Pawn

## 概述

Controller-Pawn 模式是 UE 最经典的设计模式之一：

> **Controller = 大脑（决策）** + **Pawn = 身体（执行）**

这种分离使得：
- 同一个 Pawn 可以被 AI 或玩家控制
- 玩家可以切换不同的 Pawn（如上下车）
- AI 可以替换不同的决策策略

---

## 一、Controller 体系

```
AController (抽象基类)
  ├── APlayerController (玩家控制)
  │     - 处理输入
  │     - 管理 Camera
  │     - 拥有 HUD / UI
  │     - 网络：服务器 + 拥有者客户端
  │
  └── AAIController (AI 控制)
        - 行为树 (Behavior Tree)
        - EQS (环境查询系统)
        - 黑板 (Blackboard)
        - 网络：仅服务器
```

### 1.1 PlayerController 核心职责

| 职责 | 说明 |
|------|------|
| 输入处理 | Enhanced Input System（UE5 推荐） |
| Camera 管理 | `PlayerCameraManager` |
| UI 管理 | 创建/显示/隐藏 Widget |
| Possess/UnPossess | 控制/释放 Pawn |
| 网络所有权 | 决定哪些 Actor "属于"这个玩家 |

### 1.2 PlayerController 不应该做的事
- ❌ 处理角色移动逻辑（那是 Pawn/Character 的事）
- ❌ 存储需要其他玩家看到的数据（那是 PlayerState 的事）
- ❌ 直接处理游戏规则（那是 GameMode 的事）

---

## 二、Pawn 体系

```
APawn (可被控制的基础类)
  │
  │  自带：
  │  - Possess/UnPossess 接口
  │  - 输入绑定支持
  │  - 基础移动接口 (AddMovementInput)
  │
  └── ACharacter (人形角色专用)
        自带：
        - UCapsuleComponent (碰撞胶囊体)
        - UCharacterMovementComponent (复杂移动)
        - USkeletalMeshComponent (骨骼网格体)
```

### 2.1 什么时候用 Pawn vs Character？

| 用 APawn | 用 ACharacter |
|----------|---------------|
| 载具 | 人形角色 |
| 无人机/飞行器 | NPC |
| 策略游戏中的"选中单位" | 需要行走/跳跃/游泳/飞行的角色 |
| 需要完全自定义移动的实体 | 需要 Root Motion 的角色 |
| 俯视角控制的棋子 | - |

> 💡 **你的自走棋项目**：棋子可能更适合用 APawn（不需要复杂移动），但如果有动画播放需求则用 Character。

---

## 三、Possess 机制（深入）

### 3.1 Possess 完整调用链（源码级）

```cpp
void AController::Possess(APawn* InPawn)
{
    // 1. 权限检查：只有 HasAuthority() 才能执行
    if (!HasAuthority()) return;

    // 2. 目标 Pawn 已被其他 Controller 控制 → 踢掉（后来者胜）
    if (InPawn->Controller != nullptr && InPawn->Controller != this)
        InPawn->Controller->UnPossess();

    // 3. UnPossess 自己当前的 Pawn
    APawn* OldPawn = GetPawn();
    if (OldPawn) UnPossess();

    // 4. 双向绑定
    SetPawn(InPawn);           // this->Pawn = InPawn
    InPawn->Controller = this;

    // 5. 设置网络 Owner（决定 RPC 路由）
    InPawn->SetOwner(this);

    // 6. 通知 Pawn
    InPawn->PossessedBy(this);

    // 7. PlayerController 特有：设置 ViewTarget、重启输入
    if (APlayerController* PC = Cast<APlayerController>(this))
    {
        PC->SetViewTarget(InPawn);
        PC->ClientRestart(InPawn);
    }
}
```

### 3.2 关键踩坑点

**坑1：客户端不能 Possess**

```cpp
// ❌ 客户端直接调 Possess → HasAuthority() == false，直接返回
// ✅ 通过 Server RPC 请求
UFUNCTION(Server, Reliable)
void Server_RequestPossess(APawn* Target);

void AMyPC::Server_RequestPossess_Implementation(APawn* Target)
{
    if (Target && !Target->IsPlayerControlled())
        Possess(Target);
}
```

**坑2：Possess 与 BeginPlay 时序**

```
服务器默认流程：
  1. SpawnDefaultPawnFor → Pawn.BeginPlay()  ← Controller 还是 nullptr！
  2. Possess(Pawn) → PossessedBy()

结论：Pawn::BeginPlay 中 GetController() 通常为 nullptr
```

正确做法：需要 Controller 的初始化逻辑放在 `PossessedBy`（服务器）或 `OnRep_Controller`（客户端）：

```cpp
void AMyCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    // ✅ 服务器端，Controller 一定有效
}

void AMyCharacter::OnRep_Controller()
{
    Super::OnRep_Controller();
    // ✅ 客户端通过属性复制得知 Controller 变化
}
```

**坑3：UnPossess 后旧 Pawn 的状态**
- 仍然存在于世界中（不会被销毁/GC）
- Controller 指针被清空
- Owner 被清空 → 失去网络归属 → 无法接收 Client RPC
- 需要自己缓存引用以便后续重新 Possess

**坑4：一个 Pawn 不能同时被两个 Controller Possess**
- 不是"失败"，而是**后来者自动踢掉前任**

### 3.3 Possess 与网络 Owner 链

```
PlayerController (服务器 + 拥有者客户端)
      │ Owner
      ▼
    Pawn (所有客户端都有，Owner = PC)
      │ Owner
      ▼
    子 Actor（Weapon、Inventory 等）
```

Owner 链决定了：
- `IsLocallyControlled()` 的判断
- Client/Server RPC 的路由方向
- 没有 Owner 链 = 无法 RPC，Pawn 变成"无主"Actor

### 3.4 多 Pawn 切换示例

```cpp
// 切换 Pawn（如上车）
void AMyPlayerController::EnterVehicle(AMyVehicle* Vehicle)
{
    APawn* OldPawn = GetPawn();
    UnPossess();
    OldPawn->SetActorHiddenInGame(true);
    OldPawn->SetActorEnableCollision(false);
    Possess(Vehicle);
}

// RTS：切换控制单位，旧单位交给 AI
UFUNCTION(Server, Reliable)
void AMyPC::Server_SwitchUnit(AMyUnit* NewUnit)
{
    APawn* OldPawn = GetPawn();
    Possess(NewUnit);
    if (OldPawn)
    {
        AAIController* AI = GetWorld()->SpawnActor<AAIController>();
        AI->Possess(OldPawn);
    }
}
```

### 3.5 客户端如何得知 Pawn 被 Possess？

- `APawn::Controller` 是 `UPROPERTY(ReplicatedUsing=OnRep_Controller)`
- 服务器 Possess 时修改此属性 → 属性复制到客户端 → 触发 `OnRep_Controller()`

---

## 四、输入系统（Enhanced Input）深入

### 4.1 InputComponent 优先级栈

```
高优先级
  ┌─────────────────────────────────────┐
  │  UI (UMG Widget with Focus)         │  ← 最高，可拦截所有输入
  ├─────────────────────────────────────┤
  │  PlayerController InputComponent    │  ← 全局控制（暂停菜单等）
  ├─────────────────────────────────────┤
  │  Pawn/Character InputComponent      │  ← 角色具体行为
  ├─────────────────────────────────────┤
  │  Level Blueprint InputComponent     │  ← 很少用
  └─────────────────────────────────────┘
低优先级
```

规则：栈顶先收到输入，如果消费（Consume）了，下面就收不到。

**UI 拦截输入的真正原因**：不是 Consume，而是 `SetInputMode(FInputModeUIOnly())`，输入根本不会到达 Game 层。

```cpp
// 打开背包但仍能移动：用 GameAndUI 模式
FInputModeGameAndUI InputMode;
InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
SetInputMode(InputMode);
```

### 4.2 Mapping Context 优先级

```cpp
// 数字越大优先级越高
Subsystem->AddMappingContext(DefaultMappingContext, 0);    // 基础移动
Subsystem->AddMappingContext(CombatMappingContext, 1);     // 战斗覆盖
Subsystem->AddMappingContext(VehicleMappingContext, 2);    // 载具最高
```

同一按键在多个 Context 中冲突时：**高优先级 Context 胜出，低优先级被抑制。**

```cpp
// 上车时切换 Mapping Context
void AMyPC::EnterVehicle()
{
    auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
    Subsystem->RemoveMappingContext(CharacterMappingContext);
    Subsystem->AddMappingContext(VehicleMappingContext, 0);
}
```

### 4.3 输入绑定放在哪里？

| 方式 | 适用场景 | 原因 |
|------|----------|------|
| **Controller 中管理 Mapping Context** | 全局操作、切换输入集 | 切换 Pawn 时不丢失，职责是"哪套输入生效" |
| **Pawn 中 SetupPlayerInputComponent** | 角色特有动作绑定 | Possess 时自动调用，职责是"动作怎么执行" |

```cpp
// Pawn 中绑定具体动作
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    auto* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &AMyCharacter::Jump);
    EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
}
```

**`SetupPlayerInputComponent` 执行端**：只在 `IsLocallyControlled() == true` 的端执行（拥有者客户端），DS 服务器不执行。

### 4.4 输入在网络游戏中的流向

```
[客户端]                              [服务器]
  按下W → Enhanced Input 处理           
  → 本地预测立即移动                     
  → CMC 自动发送移动数据 ──────────→  接收验证 → 权威移动
  ←──────────────────────────────── 修正（如果预测错误）
```

- 输入处理是纯本地的，服务器不处理按键
- `CharacterMovementComponent` 内置预测+修正
- 非移动操作（开火等）需自己写 Server RPC

### 4.5 Trigger 类型

| ETriggerEvent | 含义 | 典型用途 |
|---------------|------|----------|
| `Started` | 按下瞬间 | 跳跃、开火 |
| `Triggered` | 每帧持续（按住） | 移动、转向 |
| `Completed` | 松开瞬间 | 蓄力释放 |
| `Ongoing` | 按住过程中 | 蓄力进度条 |
| `Canceled` | 被打断 | 取消蓄力 |

---

## 五、自测问题

- [x] 为什么输入处理在 PlayerController 而不是 Pawn？
- [x] 一个 Pawn 被 UnPossess 后还在世界中吗？会被 GC 吗？
- [x] 多人游戏中，客户端的 PlayerController 能直接调用 Possess 吗？
- [ ] 打开 UI 后角色不能动的根本原因是什么？（InputMode，不仅是 Consume）
- [ ] `SetupPlayerInputComponent` 在哪些端执行？（只在 IsLocallyControlled 的端）
- [ ] 两个 Mapping Context 同键冲突时，低优先级会触发吗？（不会）
- [ ] Possess 时如果目标 Pawn 已有 Controller，会发生什么？（踢掉旧的，后来者胜）

---

*上一篇 ← [03_GameMode与GameState](./03_GameMode与GameState.md)*
*下一篇 → [05_PlayerState](./05_PlayerState.md)*
