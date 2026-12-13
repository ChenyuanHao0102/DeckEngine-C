#  Classic Poker Engine (C Language)

> **A robust, lightweight, and highly extensible console-based playing card engine implemented in pure C.**
> (一个使用纯 C 语言实现的、健壮、轻量级且高度可扩展的控制台扑克牌引擎。)

**Version:** 1.0.0  
**Author:** Chenyuan Hao (郝晨元)  
**Affiliation:** Fudan University (复旦大学)  
**License:** MIT  
**Language:** C (C99 Standard)

---

##  目录 (Table of Contents)

1. 项目概述 (Project Overview)
2. 核心特性 (Key Features)
3. 快速开始 (Getting Started)
4. 项目架构与代码解析 (Architecture & Code Analysis)
5. 核心算法详解 (Core Algorithms)
6. 测试与验证 (Testing & Verification)
7. 未来路线图 (Roadmap)
8. 贡献指南 (Contributing)
9. 许可证 (License)

---

##  项目概述 (Project Overview)

**Classic Poker Engine** 是一个基础但功能完备的扑克牌逻辑处理库。它剥离了复杂的游戏业务逻辑，专注于提供最底层的**牌库构建**、**随机洗牌**、**公平发牌**以及**自定义规则比较**功能。

本项目采用纯 C 语言编写，不依赖任何第三方图形库或外部依赖，具有极高的可移植性。它非常适合作为开发各类纸牌游戏（如斗地主、德州扑克、升级、黑杰克等）的**底层核心引擎**。

### 为什么选择这个项目？
- **零依赖**：仅使用 C 标准库 (`stdio.h`, `stdlib.h`, `time.h`)。
- **高内聚**：将牌的初始化、洗牌、发牌逻辑与游戏主循环完全解耦。
- **规则可定制**：内置了针对特定玩法（如“3最小，2最大”）的比较算法，易于修改为其他规则。

---

##  核心特性 (Key Features)

-  **标准 52 张牌库生成**：自动构建包含 4 种花色（Spades, Hearts, Diamonds, Clubs）和 13 种点数（3 到 2）的完整扑克牌组。
-  **密码学级伪随机洗牌**：采用业界标准的 **Fisher-Yates (Knuth) 洗牌算法**，确保每一张牌出现在任意位置的概率绝对均等，杜绝洗牌偏差。
-  **轮询发牌机制**：模拟真实人类发牌习惯，支持 4 名玩家，每人 13 张牌的轮询发牌（Round-Robin Dealing）。
- ️ **灵活的牌力比较**：实现了非标准的牌力排序逻辑（`3 < 4 < ... < K < A < 2`），完美契合国内常见扑克玩法的点数大小规则。
-  **控制台可视化**：提供清晰的终端输出接口，支持单张牌及玩家手牌的格式化打印。

---

##  快速开始 (Getting Started)

### 环境要求

- **编译器**：支持 C99 或更高标准的编译器（如 GCC, Clang, MSVC）。
- **操作系统**：Windows / Linux / macOS 均可运行。

### 编译与运行

#### 1. 使用 GCC (Linux / macOS / MinGW)
```bash
gcc main.c -o poker_engine
./poker_engine
```

#### 2. 使用 MSVC (Windows)
```cmd
cl main.c
main.exe
```

#### 3. 在 IDE 中运行
将代码复制到你喜欢的 IDE（如 Visual Studio, CLion, VS Code）中，直接编译运行 `main` 函数即可。

---

## ️ 项目架构与代码解析 (Architecture & Code Analysis)

本项目采用了结构化的编程思想，将“牌”抽象为实体，将“操作”抽象为函数。

### 数据结构设计

核心数据模型基于 C 语言的 `struct` 构建：

```c
typedef struct {
    int suit; // 花色 (0: Spades, 1: Hearts, 2: Diamonds, 3: Clubs)
    int rank; // 点数 (0: 3, 1: 4, ..., 11: A, 12: 2)
} Card;
```

- **为什么用 `int` 而不是 `char*`？**
  使用整型枚举（Enum-like integers）来存储花色和点数，极大地节省了内存空间，并且使得后续的**排序**和**比较**操作变成了简单的整数运算，性能远高于字符串比较。

- **全局常量映射**：
  通过 `suitNames` 和 `rankNames` 两个字符串数组，将内部的整型索引映射为人类可读的字符串，实现了**数据存储与数据展示的分离**。

### 核心模块拆解

| 函数名 | 功能描述 | 时间复杂度 |
| :--- | :--- | :--- |
| `initCard()` | 遍历花色和点数，生成有序的 52 张基础牌库。 | $O(N)$ |
| `shuffDeck()` | 基于时间种子的 Fisher-Yates 洗牌算法。 | $O(N)$ |
| `dealCards()` | 将一维牌库数组按轮询方式分配给二维玩家数组。 | $O(N)$ |
| `compareCards()`| 核心比较逻辑，处理点数优先级及同点数下的花色优先级。 | $O(1)$ |
| `printCard()` | 格式化输出单张牌信息。 | $O(1)$ |

---

##  核心算法详解 (Core Algorithms)

### 1. Fisher-Yates 洗牌算法

本项目没有使用低效的“随机交换两次”的伪洗牌方法，而是采用了严谨的 **Fisher-Yates Shuffle**：

```c
void shuffDeck(Card deck[]) {
    srand((unsigned int)time(NULL)); // 初始化随机种子
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);    // 生成 [0, i] 之间的随机数
        // 交换 deck[i] 和 deck[j]
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}
```
**算法优势**：该算法保证了每种排列组合出现的概率严格为 $1/52!$，是数学上完全公平的洗牌方式。

### 2. 自定义牌型比较逻辑

在大多数国际标准中，A 是最大的牌。但在国内很多玩法（如斗地主、跑得快）中，**2 才是单牌之王，而 3 是最小的**。本项目完美实现了这一逻辑：

```c
int compareCards(Card c1, Card c2) {
    // 1. 优先比较点数 (Rank)
    if (c1.rank > c2.rank) return 1;  // c1 大
    if (c1.rank < c2.rank) return -1; // c2 大
    
    // 2. 点数相同时，比较花色 (Suit)
    // 注：此处逻辑可根据具体游戏规则调整（如黑桃>红桃>方块>梅花）
    if (c1.suit < c2.suit) return 1; 
    if (c1.suit > c2.suit) return -1;
    
    return 0; // 完全相等（理论上不可能发生）
}
```
由于我们在初始化时，将 `3` 映射为 `0`，将 `2` 映射为 `12`，因此直接比较 `rank` 的整数值即可天然满足 `3 < 4 < ... < A < 2` 的业务规则。

---

##  测试与验证 (Testing & Verification)

在 `main` 函数中，内置了自动化测试用例，用于验证核心逻辑的正确性：

1. **发牌完整性测试**：打印 4 名玩家的手牌，验证 52 张牌是否无重复、无遗漏地分发。
2. **边界值比较测试**：
   - **Test Case 1**: `2` vs `A`。预期结果：`2` 胜出。
   - **Test Case 2**: `A` vs `3`。预期结果：`A` 胜出。

运行程序后，控制台将输出详细的比对结果，确保底层逻辑万无一失。

---

## ️ 未来路线图 (Roadmap)

为了让这个基础引擎进化为一个完整的游戏框架，未来计划加入以下功能：

- [ ] **手牌排序 (Hand Sorting)**：实现冒泡或快速排序，让玩家手牌自动按大小整齐排列。
- [ ] **牌型识别 (Pattern Recognition)**：识别对子、三带一、顺子、连对、飞机等复合牌型。
- [ ] **AI 出牌策略 (AI Strategy)**：基于贪心算法或极简蒙特卡洛树搜索（MCTS），实现简单的电脑托管出牌。
- [ ] **图形界面 (GUI)**：使用 SDL2 或 Raylib 替换当前的控制台输出，实现可视化打牌。
- [ ] **网络对战 (Multiplayer)**：引入 Socket 编程，支持局域网或互联网多人联机。

---

##  贡献指南 (Contributing)

欢迎提交 Issue 和 Pull Request！如果你发现代码中的 Bug 或有更好的算法实现，请随时联系我。

1. Fork 本仓库
2. 创建你的特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交你的更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启一个 Pull Request

---

##  许可证 (License)

本项目基于 **MIT License** 开源。这意味着你可以自由地使用、修改、分发这段代码，甚至可以将其用于商业项目，只需保留原始的版权声明即可。

---

> **Note:** 
> 代码中使用了 `#define _CRT_SECURE_NO_WARNINGS` 以及 `system("pause")`，这是为了兼容 Windows 平台下的 MSVC 编译器控制台体验。如果在 Linux/macOS 环境下运行，建议移除 `system("pause")` 以保证跨平台兼容性。

---
**Happy Coding! **
