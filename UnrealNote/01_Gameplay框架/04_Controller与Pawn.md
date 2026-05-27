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

## 三、Possess 机制

### 3.1 Possess 流程

```
Controller->Possess(NewPawn)
    │
    ├── UnPossess 旧 Pawn（如果有）
    │     └── 旧Pawn->OnUnPossessed(this)
    │
    ├── 设置 Controller->Pawn = NewPawn
    ├── 设置 NewPawn->Controller = this
    │
    └── NewPawn->OnPossessed(this)
          └── 触发 ReceiveControllerChanged
```

### 3.2 代码示例

```cpp
// 切换 Pawn（如上车）
void AMyPlayerController::EnterVehicle(AMyVehicle* Vehicle)
{
    APawn* OldPawn = GetPawn();
    
    // 先 UnPossess 当前角色
    UnPossess();
    
    // 隐藏旧角色（或保留在原地）
    OldPawn->SetActorHiddenInGame(true);
    OldPawn->SetActorEnableCollision(false);
    
    // Possess 载具
    Possess(Vehicle);
}
```

### 3.3 网络中的 Possess
- Possess **只能在服务器调用**
- 客户端需要 Possess 时，要通过 Server RPC 请求

---

## 四、输入系统（Enhanced Input）

UE5 推荐使用 Enhanced Input System：

```
InputAction (定义动作：如"跳跃"、"开火")
     │
InputMappingContext (定义按键映射：空格→跳跃)
     │
PlayerController (绑定和管理)
     │
     ▼
Pawn/Character (执行动作)
```

### 4.1 基础设置

```cpp
// 在 PlayerController 中设置输入映射
void AMyPlayerController::BeginPlay()
{
    Super::BeginPlay();
    
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }
}
```

---

## 五、自测问题

- [ ] 为什么输入处理在 PlayerController 而不是 Pawn？
- [ ] 一个 Pawn 被 UnPossess 后还在世界中吗？会被 GC 吗？
- [ ] AI 从行为树驱动的机制是什么？（提示：Task → AIController → Pawn）
- [ ] 多人游戏中，客户端的 PlayerController 能直接调用 Possess 吗？

---

*上一篇 ← [03_GameMode与GameState](./03_GameMode与GameState.md)*
*下一篇 → [05_PlayerState](./05_PlayerState.md)*
