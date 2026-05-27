# GameMode 与 GameState

## 概述

GameMode 和 GameState 是 UE Gameplay 框架中管理"游戏规则"的核心类对。

- **GameMode** = 裁判（决定规则，仅服务器）
- **GameState** = 记分板（记录状态，所有端可见）

---

## 一、GameMode 详解

### 1.1 职责

| 职责 | 说明 |
|------|------|
| 决定玩家使用的 Pawn 类 | `DefaultPawnClass` |
| 决定 PlayerController 类 | `PlayerControllerClass` |
| 决定玩家出生点 | `FindPlayerStart()` / `ChoosePlayerStart()` |
| 管理玩家加入/退出 | `Login()` / `Logout()` |
| 处理游戏流程（开始/结束） | `StartMatch()` / `EndMatch()` |
| 处理玩家死亡后的重生逻辑 | `RestartPlayer()` |

### 1.2 GameModeBase vs GameMode

```
AGameModeBase (基础版)
  └── AGameMode (扩展版，带 Match 状态机)
        - WaitingToStart → InProgress → WaitingPostMatch → LeavingMap
        - 适合竞技类游戏（有明确的局开始/结束）
```

> 💡 **建议**：如果你的游戏没有"一局"的概念（如开放世界），用 `GameModeBase` 即可。

### 1.3 核心代码模式

```cpp
// MyGameMode.h
UCLASS()
class AMyGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AMyGameMode();
    
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;
    
    // 自定义：玩家死亡处理
    void PlayerDied(APlayerController* DeadPlayer);
};
```

### 1.4 关键特性
- ⚠️ **仅存在于服务器**（客户端获取 GameMode 会返回 nullptr）
- 每个 Level 可以设置不同的 GameMode
- 可通过 URL 参数在运行时指定：`?game=/Script/MyGame.MyGameMode`

---

## 二、GameState 详解

### 2.1 职责

| 职责 | 说明 |
|------|------|
| 存储需要所有玩家可见的游戏数据 | 比分、时间、比赛阶段 |
| 持有 PlayerState 数组 | `PlayerArray` |
| 作为 GameMode 的"公共广播频道" | GameMode 把需要同步的信息写入 GameState |

### 2.2 典型使用

```cpp
// MyGameState.h
UCLASS()
class AMyGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    // 所有人可见的游戏时间
    UPROPERTY(Replicated)
    float MatchElapsedTime;
    
    // 所有人可见的游戏阶段
    UPROPERTY(ReplicatedUsing = OnRep_CurrentPhase)
    EGamePhase CurrentPhase;
    
    UFUNCTION()
    void OnRep_CurrentPhase();
};
```

### 2.3 访问方式

```cpp
// 任何地方都可以获取 GameState
AMyGameState* GS = GetWorld()->GetGameState<AMyGameState>();

// 在 Actor 中
AMyGameState* GS = Cast<AMyGameState>(GetWorld()->GetGameState());
```

---

## 三、GameMode 和 GameState 的协作模式

```
┌───────────── 服务器 ─────────────┐     ┌────── 客户端 ──────┐
│                                    │     │                     │
│  GameMode                          │     │                     │
│  ├─ 判断：玩家A 击杀了 玩家B        │     │                     │
│  ├─ 操作：给 A 的 PlayerState +1 分 │     │                     │
│  └─ 操作：更新 GameState 的排名     │     │                     │
│         │                          │     │                     │
│         ▼ (写入)                    │     │                     │
│  GameState                         │────►│  GameState (副本)   │
│  ├─ 排名数据                        │复制  │  ├─ 排名数据         │
│  └─ 比赛时间                        │     │  └─ 比赛时间         │
│                                    │     │                     │
└────────────────────────────────────┘     └─────────────────────┘
```

---

## 四、与你项目的关联

### 商店系统应该放在哪？
- 如果商店是**全局的**（所有人看到同样的商品）→ GameState 或 Subsystem
- 如果商店是**个人的**（每人不同）→ PlayerState 或 PlayerController 的 Component
- 如果商店有**购买规则**（如限购）→ 规则逻辑放 GameMode，状态放 GameState

### 开放世界中的 GameMode 选择
- 开放世界通常没有"一局"的概念 → 用 `AGameModeBase`
- 但如果有副本/关卡切换 → 可以在副本 Level 用不同的 GameMode

---

## 五、自测问题

- [ ] 客户端如何获取 GameMode 中定义的规则信息？
- [ ] GameState 和 GameInstance 的区别？生命周期有什么不同？
- [ ] 什么数据应该放 GameState？什么应该放 PlayerState？
- [ ] 如果你的游戏有"匹配 → 准备 → 战斗 → 结算"流程，应该用 GameModeBase 还是 GameMode？

---

*上一篇 ← [02_Actor生命周期](./02_Actor生命周期.md)*
*下一篇 → [04_Controller与Pawn](./04_Controller与Pawn.md)*
