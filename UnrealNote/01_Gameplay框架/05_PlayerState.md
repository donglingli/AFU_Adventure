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

## 二、PlayerState 的特点

| 特点 | 说明 |
|------|------|
| 被复制到所有客户端 | 每个人都能看到所有玩家的 PlayerState |
| 生命周期 > Pawn | Pawn 死了 PlayerState 还在 |
| 由 GameMode 创建 | 玩家加入时自动创建 |
| 归属于 PlayerController | 通过 `Controller->PlayerState` 访问 |
| 在 GameState 中统一管理 | `GameState->PlayerArray` |

## 三、典型使用

```cpp
UCLASS()
class AMyPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    // 玩家队伍
    UPROPERTY(Replicated)
    ETeamType Team;
    
    // 击杀数
    UPROPERTY(Replicated)
    int32 Kills;
    
    // 死亡数
    UPROPERTY(Replicated)
    int32 Deaths;
    
    // 玩家等级
    UPROPERTY(ReplicatedUsing = OnRep_Level)
    int32 PlayerLevel;
    
    UFUNCTION()
    void OnRep_Level();
};
```

## 四、访问方式

```cpp
// 从 PlayerController 获取
AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();

// 从 Pawn 获取
AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();

// 从 GameState 遍历所有玩家
for (APlayerState* PS : GetWorld()->GetGameState()->PlayerArray)
{
    AMyPlayerState* MyPS = Cast<AMyPlayerState>(PS);
}
```

## 五、自测问题

- [ ] Pawn 死亡后数据怎么保留？（答案就是 PlayerState）
- [ ] PlayerState 在客户端是只读的吗？修改应该在哪里进行？
- [ ] 你的商店系统中"玩家已购买物品列表"应该放 PlayerState 还是 PlayerController？

---

*上一篇 ← [04_Controller与Pawn](./04_Controller与Pawn.md)*
*下一篇 → [06_Component系统](./06_Component系统.md)*
