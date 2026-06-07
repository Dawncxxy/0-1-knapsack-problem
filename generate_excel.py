import pandas as pd
import random

print("开始生成Excel文件...")

# 生成1000个物品的数据
random.seed(42)
items_data = []
for i in range(1, 1001):
    weight = random.randint(1, 100)
    value = round(random.randint(0, 90000) / 100.0 + 100.0, 2)
    items_data.append([i, weight, value])

# 创建物品清单DataFrame
df_items = pd.DataFrame(items_data, columns=['物品编号', '物品重量', '物品价值'])

# 读取实验结果数据
results_data = []
try:
    with open('knapsack_results.txt', 'r', encoding='utf-8') as f:
        lines = f.readlines()
        for line in lines:
            parts = line.strip().split('\t')
            if len(parts) >= 8:
                try:
                    algo = parts[0].strip()
                    capacity = int(parts[1].strip())
                    n = int(parts[2].strip())
                    time_ms = float(parts[3].strip())
                    value = float(parts[4].strip())
                    weight = int(parts[5].strip())
                    count = int(parts[6].strip())
                    space_kb = float(parts[7].strip())
                    results_data.append([algo, capacity, n, time_ms, value, weight, count, space_kb])
                except:
                    pass
except Exception as e:
    print(f"读取实验结果文件时出错: {e}")

df_results = pd.DataFrame(results_data, columns=['算法', '容量', '物品数', '执行时间(ms)', '总价值', '总重量', '选中物品数', '空间占用(KB)'])

# 创建Excel文件
print("正在写入Excel文件...")
with pd.ExcelWriter('knapsack_experiment_data.xlsx', engine='openpyxl') as writer:
    df_items.to_excel(writer, sheet_name='表1-物品清单', index=False)
    if len(results_data) > 0:
        df_results.to_excel(writer, sheet_name='实验结果数据', index=False)

print("Excel文件已成功生成!")
print(f"物品清单: {len(df_items)} 条记录")
print(f"实验结果: {len(df_results)} 条记录")