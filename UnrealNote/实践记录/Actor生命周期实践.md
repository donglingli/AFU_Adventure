# Actor 生命周期实践记录

## 项目信息
- **项目名称**: AdventurerDiary
- **UE5版本**: 5.6.1
- **学习主题**: Actor生命周期 + C++强化
- **开始时间**: 2026-05-23
- **学习模式**: 混合模式（理论+实践）

---

## 第一步：创建UE5.6.1项目

### 操作步骤
1. **打开UE5.6.1编辑器**
   - 启动Epic Games Launcher
   - 选择UE5.6.1引擎版本
   - 点击"启动"按钮

2. **创建新项目**
   - 选择"游戏"分类
   - 选择"空白"模板
   - 项目设置：
     - 项目类型：C++
     - 目标平台：Windows
     - 项目位置：选择合适的目录
     - 项目名称：AdventurerDiary

3. **项目配置**
   - 启用光线追踪（可选）
   - 设置默认地图
   - 配置启动模块

### 预期结果
- ✅ UE5.6.1项目创建成功
- ✅ C++基础框架就绪
- ✅ 编译环境配置完成

### 实际执行
**执行时间**: 2026-05-23 15:45
**执行状态**: □ 待执行 □ 进行中 ☑ 等待用户操作
**执行结果**: 
```
等待用户执行以下操作：
1. 打开Epic Games Launcher
2. 选择UE5.6.1引擎版本并启动
3. 创建新项目：游戏 → 空白模板 → C++ → Windows
4. 项目名称：AdventurerDiary
5. 等待项目创建和首次编译完成
```

**用户操作指南**:
- 请按照上述步骤创建项目
- 创建完成后告诉我项目路径和状态
- 我会记录具体执行结果

### 遇到的问题
- [ ] 无
- [ ] 
- [ ] 

### 解决方案
- [ ] 无
- [ ] 
- [ ] 

---

## 第二步：创建基础Actor类

### 操作步骤
1. **在编辑器中创建C++类**
   - 文件 → 新建C++类
   - 选择父类：Actor
   - 类名：LifecycleTestActor
   - 路径：Source/AdventurerDiary/

2. **实现生命周期方法**
   - 构造函数：基础初始化
   - PostInitializeComponents：组件初始化后
   - BeginPlay：游戏开始
   - Tick：每帧更新
   - EndPlay：游戏结束
   - Destroyed：销毁完成

3. **添加日志输出**
   - 在每个生命周期方法中添加UE_LOG
   - 记录方法调用顺序和时间
   - 输出到控制台便于观察

### 代码实现
```cpp
// LifecycleTestActor.h
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LifecycleTestActor.generated.h"

UCLASS()
class ADVENTURERDIARY_API ALifecycleTestActor : public AActor
{
    GENERATED_BODY()
    
public:    
    ALifecycleTestActor();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    void LogLifecycleEvent(const FString& EventName);
    int32 TickCount = 0;
};
```

### 预期结果
- ✅ C++ Actor类创建成功
- ✅ 生命周期方法实现完整
- ✅ 日志输出功能正常

### 实际执行
**执行时间**: 2026-05-23 15:50
**执行状态**: □ 待执行 □ 进行中 □ 已完成
**执行结果**: 
```
等待执行...
```

---

## 第三步：测试生命周期顺序

### 操作步骤
1. **编译项目**
   - 在编辑器中编译C++代码
   - 等待编译完成

2. **在关卡中测试**
   - 将LifecycleTestActor拖入关卡
   - 运行游戏观察控制台输出
   - 记录生命周期方法调用顺序

3. **测试不同场景**
   - 已放置Actor的生命周期
   - 运行时Spawn Actor的生命周期
   - Destroy Actor的生命周期

### 预期观察结果
```
[LifecycleTestActor] Constructor
[LifecycleTestActor] PostInitializeComponents  
[LifecycleTestActor] BeginPlay
[LifecycleTestActor] Tick #1
[LifecycleTestActor] Tick #2
...
[LifecycleTestActor] EndPlay
[LifecycleTestActor] Destroyed
```

### 实际执行
**执行时间**: 待执行
**执行状态**: □ 待执行 □ 进行中 □ 已完成

---

## 第四步：C++强化实践

### 操作步骤
1. **创建现代C++风格Actor类**
   - 使用final关键字
   - 禁用拷贝操作
   - 实现现代C++特性

2. **应用C++11/14/17特性**
   - auto关键字
   - 基于范围的for循环
   - Lambda表达式
   - 智能指针

3. **性能优化实践**
   - 移动语义应用
   - 内存管理优化
   - Tick频率控制

### 预期结果
- ✅ 现代C++特性应用成功
- ✅ 代码性能优化明显
- ✅ 内存管理更加安全

### 实际执行
**执行时间**: 待执行
**执行状态**: □ 待执行 □ 进行中 □ 已完成

---

## 学习总结

### 技术要点掌握
- [ ] Actor生命周期完整流程
- [ ] 各生命周期方法的适用场景
- [ ] UE5.6.1生命周期新特性
- [ ] 现代C++在UE5中的应用
- [ ] 性能优化最佳实践

### 实践成果
- [ ] 成功创建UE5.6.1项目
- [ ] 实现完整的生命周期测试Actor
- [ ] 验证生命周期调用顺序
- [ ] 应用现代C++特性
- [ ] 完成性能优化实践

### 下一步计划
1. **GameMode与GameState学习**
2. **Controller与Pawn关系理解**  
3. **Component系统实践**
4. **Subsystem应用**

---

## 问题记录与解决方案

### 遇到的挑战
1. **问题描述**: 
   **解决方案**: 
   **解决时间**: 

2. **问题描述**: 
   **解决方案**: 
   **解决时间**: 

### 经验总结
- 
- 
- 

---

*文档持续更新中...*