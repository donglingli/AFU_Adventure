# 1.3 GameMode 与 GameState

## 核心设计哲学

| 角色 | 比喻 | 存在位置 | 核心职责 |
|------|------|----------|----------|
| **GameMode** | 裁判 | 仅服务器 | 制定规则、管理玩家、控制流程 |
| **GameState** | 记分牌 | 所有端（复制） | 存储全局状态、玩家列表 |

**为什么分离？** 防作弊 —— 规则逻辑不暴露给客户端。

---

## GameMode 核心职责

1. **决定使用哪些类** —— 配置默认 Pawn、Controller、HUD、GameState
2. **管理玩家登入/登出** —— Login → PostLogin → HandleStartingNewPlayer
3. **控制游戏流程** —— 开始/结束比赛、切换关卡
4. **生成玩家角色** —— SpawnDefaultPawnFor、RestartPlayer
5. **制定规则** —— 胜负判定、重生逻辑、积分计算

### 关键：客户端没有 GameMode！

```cpp
// 客户端调用这个会返回 nullptr！
AGameModeBase* GM = GetWorld()->GetAuthGameMode(); // 客户端 = nullptr
```

### AGameModeBase vs AGameMode

| 类 | 特点 | 适用 |
|----|------|------|
| AGameModeBase | 精简，无比赛状态机 | RPG、单人、非竞技 |
| AGameMode | 有 MatchState 管理 | FPS、MOBA 等竞技 |

> AGameMode 继承自 AGameModeBase，是子类关系。

### 玩家连接到操控角色的完整流程

```
Login()                         → 创建 PlayerController
PostLogin()                     → 初始化完成通知
HandleStartingNewPlayer()       → 准备给玩家生成角色
  └→ RestartPlayer()            → 执行生成
       ├→ FindPlayerStart()     → 找出生点
       ├→ SpawnDefaultPawnFor() → 生成 Pawn
       └→ Controller->Possess() → 控制 Pawn
```

---

## GameState 核心职责

1. **存储全局游戏状态** —— 比分、回合数、剩余时间
2. **维护玩家列表** —— `PlayerArray`（所有 PlayerState）
3. **所有端可访问** —— 客户端安全读取

### 属性复制要点

```cpp
// .h 中声明
UPROPERTY(Replicated)
float GameElapsedTime;

// .cpp 中注册
void AMyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMyGameState, GameElapsedTime);
}
```

需要包含 `#include "Net/UnrealNetwork.h"`

---

## 职责划分实例（5v5 射击）

**GameMode（服务器）：**
- 判断击杀有效性
- 计算积分规则
- 判断胜负条件
- 控制重生

**GameState（所有端）：**
- A 队分数 / B 队分数
- 比赛剩余时间
- 当前回合
- 玩家列表

---

## 实战代码位置

- `AFU_AdventureGameState.h/.cpp` —— 自定义 GameState
- `AFU_AdventureGameMode.h/.cpp` —— 重写 PostLogin/Logout

### 关键实现

1. GameMode 构造函数中设置 `GameStateClass`
2. PostLogin 中记录玩家加入并更新计数
3. GameState 的 Tick 中累加游戏时间（仅服务器 HasAuthority）
4. 通过 GetLifetimeReplicatedProps 注册复制属性

---

## 学习要点总结

- `HasAuthority()` —— 判断是否为服务器端
- `GetGameState<T>()` —— 安全获取 GameState 的模板方法
- GameMode 只活在服务器，客户端获取会得到 nullptr
- Pawn 切换通过 GameMode 的 RestartPlayer 系列函数处理
