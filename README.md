# 0-1 背包问题算法性能分析

## 项目简介

本项目使用C语言实现了四种经典的0-1背包问题求解算法，并通过实验对比分析它们的性能差异。

- **蛮力法 (Brute Force)** - 时间复杂度 O(2ⁿ)
- **动态规划法 (Dynamic Programming)** - 时间复杂度 O(nC)
- **贪心法 (Greedy Algorithm)** - 时间复杂度 O(n log n)
- **回溯法 (Backtracking)** - 时间复杂度 O(2ⁿ)

## 实验配置

| 参数 | 取值范围 |
|------|----------|
| 物品数量 | 10, 15, 20, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 20000, 40000, 80000, 160000, 320000 |
| 背包容量 | 10000, 100000, 1000000 |
| 物品重量 | 1~100（随机整数） |
| 物品价值 | 100~1000（随机浮点数，保留两位小数） |

## 项目结构

```
├── knapsack_experiment.c      # 核心C程序（四种算法实现）
├── knapsack_experiment.exe    # 编译后的可执行文件
├── knapsack_results.txt       # 实验结果数据
├── plot_results.py            # Python绘图脚本
├── execution_time_comparison.png  # 执行时间对比图
├── value_comparison.png       # 总价值对比图
├── space_usage_comparison.png # 空间占用对比图
├── experiment_report.md       # 完整实验报告
├── run_experiment.bat         # 一键运行脚本
├── requirements.txt           # Python依赖清单
├── README.md                  # 项目说明文档
└── LICENSE                    # MIT许可证
```

## 算法理论分析

| 算法 | 时间复杂度 | 空间复杂度 | 是否最优解 |
|------|-----------|-----------|-----------|
| 蛮力法 | O(2ⁿ) | O(n) | 是 |
| 动态规划 | O(nC) | O(nC) | 是 |
| 贪心法 | O(n log n) | O(n) | 否 |
| 回溯法 | O(2ⁿ) | O(n) | 是 |

## 快速开始

### 环境要求

- **C语言编译器**: GCC (MinGW) 或其他C编译器
- **Python**: Python 3.x + Matplotlib + NumPy

### 安装Python依赖

```bash
pip install matplotlib numpy
```

### 运行实验

**方式一：一键运行**
```bash
# Windows
run_experiment.bat
```

**方式二：手动运行**
```bash
# 1. 编译C程序
gcc -o knapsack_experiment.exe knapsack_experiment.c -O2 -std=c99

# 2. 运行实验生成数据
./knapsack_experiment.exe

# 3. 生成图表和报告
python plot_results.py
```

## 实验结果

### 执行时间对比

![执行时间对比](execution_time_comparison.png)

### 总价值对比

![总价值对比](value_comparison.png)

### 空间占用对比

![空间占用对比](space_usage_comparison.png)

## 主要结论

1. **小规模问题（n ≤ 30）**
   - 蛮力法和回溯法可以得到精确最优解
   - 适用于验证其他算法的正确性

2. **中等规模问题**
   - 动态规划法是最佳选择
   - 能在合理时间内得到最优解

3. **大规模问题**
   - 贪心法是唯一可行的选择
   - 虽然不能保证最优解，但执行效率极高
   - 实际应用中往往能得到接近最优的解

4. **空间效率**
   - 贪心法空间复杂度最低 O(n)
   - 动态规划法空间需求较大 O(nC)
   - 当背包容量很大时，动态规划法可能无法执行

## 详细报告

完整的实验报告请查看 [experiment_report.md](experiment_report.md)

## 许可证

本项目采用 MIT 许可证，详见 [LICENSE](LICENSE)

## 作者

Dawncxxy

## 参考资料

- 0-1背包问题经典算法理论
- 算法时间复杂度与空间复杂度分析