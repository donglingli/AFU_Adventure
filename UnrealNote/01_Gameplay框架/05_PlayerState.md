# PlayerState

## 概述

PlayerState 是**每个玩家的公共名片**，存储需要被所有人知道的玩家信息。

> 关键词：**公共的**、**持久的**（相对于 Pawn 的临时性）、**被复制到所有客户端的**

---

## 一、PlayerState 的定位

```
┌─────────────────────────────────────────────────┐
│  数据该放哪？                                     │
├─────────────────────────────────────────────────┤
│                                                   │
│  只有自己关心？ ──────► PlayerController           │
│  （UI 设置、输入状态）                             │
│                                                   │
│  所有人需要看到？ ────► PlayerState               │
│  （名字、分数、队伍）                              │
│                                                   │
│  全局游戏数据？ ──────► GameState                  │
│  （比赛时间、全局事件）                            │
│                                                   │
│  跨关卡持久？ ────────► GameInstance / SaveGame    │
│  （存档、全局设置）                                │
│                                                   │
└─────────────────────────────────────────────────┘
```

## 二、创建时机与生命周期

```
玩家登录流程：
  GameMode::Login()
    → SpawnPlayerState()          ← PlayerState 最先创建
    → PlayerController->PlayerState = NewPS
    → GameState->PlayerArray.Add(NewPS)
  GameMode::PostLogin()
    → SpawnDefaultPawnFor()       ← Pawn 后创建
    → Possess(Pawn)

断线处理：
  玩家断线 → PlayerState 从 PlayerArray 移入 InactivePlayerArray
  玩家重连 → 通过 UniqueId 匹配复用旧 PlayerState（数据不丢）
```

**关键**：PlayerState 在 Pawn 之前创建，且断线不销毁（等待重连复用）。

## 三、PlayerState 的特点

| 特点 | 说明 |
|------|------|
| 被复制到所有客户端 | 每个人都能看到所有玩家的 PlayerState |
| 生命周期 > Pawn | Pawn 死了 PlayerState 还在 |
| 由 GameMode 创建 | 玩家加入时自动创建 |
| 归属于 PlayerController | 通过 `Controller->PlayerState` 访问 |
| 在 GameState 中统一管理 | `GameState->PlayerArray` |
| 断线不销毁 | 移入 InactivePlayerArray 等待重连 |

## 四、数据归属对照表（高频面试题）

| 数据 | 放哪 | 原因 |
|------|------|------|
| 玩家名字、分数、队伍 | PlayerState | 所有人要看到 |
| 击杀/死亡数 | PlayerState | Pawn 死了数据不能丢 |
| 货币、私密数据 | PlayerState + COND_OwnerOnly | 只有自己能看 |
| 输入设置、灵敏度 | PlayerController | 纯本地状态 |
| 当前打开的 UI 面板 | PlayerController | 纯本地状态 |
| 血量、蓝量 | Pawn（或 AttributeSet） | 属于角色实体 |
| 装备栏、背包 | PlayerState 或独立组件 | Pawn 死后重生要保留 |
| Buff/Debuff | Pawn（GAS管理） | 死亡清除 |
| 全局排行榜 | GameState | 全局数据 |

## 五、网络同步机制

### 5.1 复制条件

```cpp
void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    
    // 复制给所有人（默认）
    DOREPLIFETIME(AMyPlayerState, Kills);
    DOREPLIFETIME(AMyPlayerState, Deaths);
    DOREPLIFETIME(AMyPlayerState, Team);
    
    // 只复制给拥有者（私密数据）
    DOREPLIFETIME_CONDITION(AMyPlayerState, Gold, COND_OwnerOnly);
    
    // 带通知的复制
    DOREPLIFETIME(AMyPlayerState, PlayerLevel);
}
```

| 复制条件 | 含义 | 使用场景 |
|----------|------|----------|
| `COND_None`（默认） | 所有客户端都能看到 | 名字、队伍、分数 |
| `COND_OwnerOnly` | 只有自己能看到 | 货币、背包详情 |
| `COND_SkipOwner` | 除了自己以外都能看到 | 很少用 |
| `COND_InitialOnly` | 只在首次复制 | 队伍（加入后不变） |

### 5.2 修改权限

**核心原则：PlayerState 只在服务器修改，客户端通过属性复制获得更新。**

```cpp
// ❌ 客户端直接改 → 不会同步到服务器
GetPlayerState<AMyPlayerState>()->Kills++;  // 只改了本地！

// ✅ 方式1：GameMode 中修改（推荐）
void AMyGameMode::OnPlayerKill(AController* Killer, AController* Victim)
{
    if (AMyPlayerState* KillerPS = Killer->GetPlayerState<AMyPlayerState>())
        KillerPS->Kills++;
    if (AMyPlayerState* VictimPS = Victim->GetPlayerState<AMyPlayerState>())
        VictimPS->Deaths++;
}

// ✅ 方式2：Server RPC
UFUNCTION(Server, Reliable)
void AMyPC::Server_RequestAddScore_Implementation()
{
    GetPlayerState<AMyPlayerState>()->Kills++;
}
```

## 六、PlayerState 与 Controller/Pawn 的关系

```
服务器：
  PlayerController（不变）─→ PlayerState（不变）
        │                         │
        │ Possess（可换 Pawn）     │ Replicated to ALL
        ▼                         ▼
      Pawn（可死亡重生）    所有客户端都有副本

客户端A（自己）：
  PlayerController ─→ PlayerState（由服务器复制来，本地只读）
        │
        ▼
      Pawn

客户端B（看别人）：
  ❌ 没有对方的 PlayerController
  ✅ 有对方的 PlayerState  ← 这就是为什么公共数据放 PlayerState
  ✅ 有对方的 Pawn
```

**Pawn 死后重生访问 PlayerState**：不需要额外绑定，因为 PlayerController 没变，PS 自然还在：
```cpp
// 新 Pawn 中
AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();  // Pawn→Controller→PlayerState
```

## 七、实战代码：带 RepNotify 的记分板

```cpp
// MyPlayerState.h
UCLASS()
class AMyPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    UPROPERTY(ReplicatedUsing=OnRep_Score)
    int32 TotalScore = 0;

    UPROPERTY(Replicated)
    int32 Kills = 0;

    UPROPERTY(Replicated)
    int32 Deaths = 0;

    UPROPERTY(Replicated)
    uint8 TeamID = 0;

    UPROPERTY(ReplicatedUsing=OnRep_Gold, Replicated)
    int32 Gold = 0;  // COND_OwnerOnly

    // UI 监听委托
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
    UPROPERTY(BlueprintAssignable)
    FOnScoreChanged OnScoreChanged;

    UFUNCTION()
    void OnRep_Score();

    UFUNCTION()
    void OnRep_Gold();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

// MyPlayerState.cpp
void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMyPlayerState, TotalScore);
    DOREPLIFETIME(AMyPlayerState, Kills);
    DOREPLIFETIME(AMyPlayerState, Deaths);
    DOREPLIFETIME(AMyPlayerState, TeamID);
    DOREPLIFETIME_CONDITION(AMyPlayerState, Gold, COND_OwnerOnly);
}

void AMyPlayerState::OnRep_Score()
{
    OnScoreChanged.Broadcast(TotalScore);  // 通知 UI 刷新
}

void AMyPlayerState::OnRep_Gold()
{
    // 通知本地 UI 刷新货币显示
}
```

## 八、观战系统与 COND_OwnerOnly

- 观战者有自己的 NetConnection，不是被观战者的 Owner
- 所以 `COND_OwnerOnly` 的数据观战者**默认看不到**
- 解决方案：
  1. 改为 `COND_None`（所有人可见，但失去隐私性）
  2. 服务器通过 RPC 主动推送给观战者
  3. UE5.1+ 可用 `COND_ReplayOrOwner`

## 九、访问方式汇总

```cpp
// 从 PlayerController 获取
AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();

// 从 Pawn 获取（内部走 Pawn→Controller→PS）
AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();

// 从 GameState 遍历所有在线玩家
for (APlayerState* PS : GetWorld()->GetGameState()->PlayerArray)
{
    AMyPlayerState* MyPS = Cast<AMyPlayerState>(PS);
}

// 遍历断线玩家
for (APlayerState* PS : GetWorld()->GetGameState()->InactivePlayerArray)
{
    // 断线但数据保留的玩家
}
```

## 十、自测问题

- [x] Pawn 死亡后数据怎么保留？— PlayerState 属于 Controller，不随 Pawn 销毁
- [x] PlayerState 在客户端是只读的吗？— 可以改本地值但不会同步，实际只在服务器修改
- [x] 货币为什么用 COND_OwnerOnly？— 隐私数据，只有自己能看到
- [x] 断线后其他玩家能看到数据吗？— 能，PS 移入 InactivePlayerArray 不销毁
- [x] 新 Pawn 如何访问旧 PlayerState？— 通过 Controller（不变）自动关联
- [x] 观战者能看到 COND_OwnerOnly 数据吗？— 默认不能，需额外处理

---

*上一篇 ← [04_Controller与Pawn](./04_Controller与Pawn.md)*
*下一篇 → [06_Component系统](./06_Component系统.md)*
