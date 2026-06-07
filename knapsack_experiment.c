#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    int weight;
    double value;
    int index;
} Item;

typedef struct {
    int *selected;
    int count;
    double total_value;
    int total_weight;
} Solution;

Item* generate_data(int n, unsigned int seed) {
    Item *items = (Item *)malloc(n * sizeof(Item));
    srand(seed);
    int i;
    for (i = 0; i < n; i++) {
        items[i].weight = (rand() % 100) + 1;
        items[i].value = (rand() % 90001) / 100.0 + 100.0;
        items[i].index = i;
    }
    return items;
}

Solution brute_force(Item *items, int n, int capacity) {
    Solution sol;
    sol.selected = (int *)calloc(n, sizeof(int));
    sol.total_value = 0;
    sol.total_weight = 0;
    sol.count = 0;
    
    if (n > 20) {
        printf("BRUTE\t%d\t%d\tSKIP\t-\t-\t-\t-\n", capacity, n);
        return sol;
    }
    
    unsigned long long max_mask = 1ULL << n;
    unsigned long long mask;
    int i;
    
    for (mask = 0; mask < max_mask; mask++) {
        int current_weight = 0;
        double current_value = 0;
        
        for (i = 0; i < n; i++) {
            if (mask & (1ULL << i)) {
                current_weight += items[i].weight;
                current_value += items[i].value;
            }
        }
        
        if (current_weight <= capacity && current_value > sol.total_value) {
            sol.total_value = current_value;
            sol.total_weight = current_weight;
            sol.count = 0;
            for (i = 0; i < n; i++) {
                sol.selected[i] = (mask & (1ULL << i)) ? 1 : 0;
                if (sol.selected[i]) sol.count++;
            }
        }
    }
    return sol;
}

Solution dynamic_programming(Item *items, int n, int capacity) {
    Solution sol;
    sol.selected = (int *)calloc(n, sizeof(int));
    sol.total_value = 0;
    sol.total_weight = 0;
    sol.count = 0;
    
    if ((long long)n * capacity > 1000000000) {
        printf("DP\t%d\t%d\tSKIP\t-\t-\t-\t-\n", capacity, n);
        return sol;
    }
    
    double **dp = (double **)malloc((n + 1) * sizeof(double *));
    int i, w;
    for (i = 0; i <= n; i++) {
        dp[i] = (double *)calloc(capacity + 1, sizeof(double));
    }
    
    for (i = 1; i <= n; i++) {
        for (w = 0; w <= capacity; w++) {
            if (items[i-1].weight <= w) {
                double take = dp[i-1][w - items[i-1].weight] + items[i-1].value;
                double not_take = dp[i-1][w];
                dp[i][w] = (take > not_take) ? take : not_take;
            } else {
                dp[i][w] = dp[i-1][w];
            }
        }
    }
    
    sol.total_value = dp[n][capacity];
    
    int remaining = capacity;
    for (i = n; i > 0; i--) {
        if (dp[i][remaining] != dp[i-1][remaining]) {
            sol.selected[i-1] = 1;
            sol.count++;
            remaining -= items[i-1].weight;
        }
    }
    sol.total_weight = capacity - remaining;
    
    for (i = 0; i <= n; i++) free(dp[i]);
    free(dp);
    
    return sol;
}

int compare_ratio(const void *a, const void *b) {
    Item *ia = (Item *)a;
    Item *ib = (Item *)b;
    double ratio_a = ia->value / ia->weight;
    double ratio_b = ib->value / ib->weight;
    if (ratio_a > ratio_b) return -1;
    if (ratio_a < ratio_b) return 1;
    return 0;
}

Solution greedy(Item *items, int n, int capacity) {
    Solution sol;
    sol.selected = (int *)calloc(n, sizeof(int));
    sol.total_value = 0;
    sol.total_weight = 0;
    sol.count = 0;
    
    Item *sorted = (Item *)malloc(n * sizeof(Item));
    memcpy(sorted, items, n * sizeof(Item));
    qsort(sorted, n, sizeof(Item), compare_ratio);
    
    int remaining = capacity;
    int i;
    for (i = 0; i < n; i++) {
        if (sorted[i].weight <= remaining) {
            sol.selected[sorted[i].index] = 1;
            sol.total_value += sorted[i].value;
            sol.total_weight += sorted[i].weight;
            remaining -= sorted[i].weight;
            sol.count++;
        }
    }
    
    free(sorted);
    return sol;
}

double backtrack_helper(Item *items, int n, int capacity, int index, 
                        int current_weight, double current_value, 
                        int *temp_selected, Solution *best) {
    if (index == n) {
        if (current_value > best->total_value) {
            best->total_value = current_value;
            best->total_weight = current_weight;
            best->count = 0;
            int i;
            for (i = 0; i < n; i++) {
                best->selected[i] = temp_selected[i];
                if (temp_selected[i]) best->count++;
            }
        }
        return current_value;
    }
    
    double upper_bound = current_value;
    int remaining_weight = capacity - current_weight;
    int i;
    for (i = index; i < n; i++) {
        if (items[i].weight <= remaining_weight) {
            upper_bound += items[i].value;
            remaining_weight -= items[i].weight;
        }
    }
    
    if (upper_bound <= best->total_value) {
        return current_value;
    }
    
    backtrack_helper(items, n, capacity, index + 1, current_weight, 
                     current_value, temp_selected, best);
    
    if (items[index].weight <= capacity - current_weight) {
        temp_selected[index] = 1;
        backtrack_helper(items, n, capacity, index + 1, 
                         current_weight + items[index].weight,
                         current_value + items[index].value, 
                         temp_selected, best);
        temp_selected[index] = 0;
    }
    
    return best->total_value;
}

Solution backtracking(Item *items, int n, int capacity) {
    Solution sol;
    sol.selected = (int *)calloc(n, sizeof(int));
    sol.total_value = 0;
    sol.total_weight = 0;
    sol.count = 0;
    
    if (n > 30) {
        printf("BACK\t%d\t%d\tSKIP\t-\t-\t-\t-\n", capacity, n);
        return sol;
    }
    
    Item *sorted = (Item *)malloc(n * sizeof(Item));
    memcpy(sorted, items, n * sizeof(Item));
    qsort(sorted, n, sizeof(Item), compare_ratio);
    
    int *index_map = (int *)malloc(n * sizeof(int));
    int i;
    for (i = 0; i < n; i++) {
        index_map[i] = sorted[i].index;
    }
    
    int *temp_selected = (int *)calloc(n, sizeof(int));
    Solution best;
    best.selected = (int *)calloc(n, sizeof(int));
    best.total_value = 0;
    best.total_weight = 0;
    best.count = 0;
    
    backtrack_helper(sorted, n, capacity, 0, 0, 0, temp_selected, &best);
    
    for (i = 0; i < n; i++) {
        if (best.selected[i]) {
            sol.selected[index_map[i]] = 1;
            sol.count++;
        }
    }
    sol.total_value = best.total_value;
    sol.total_weight = best.total_weight;
    
    free(sorted);
    free(index_map);
    free(temp_selected);
    free(best.selected);
    
    return sol;
}

void free_solution(Solution sol) {
    if (sol.selected) free(sol.selected);
}

void print_selected_items(FILE *fp, Item *items, Solution sol, int n) {
    fprintf(fp, "选中物品详情:\n");
    fprintf(fp, "编号\t重量\t价值\n");
    for (int i = 0; i < n; i++) {
        if (sol.selected[i]) {
            fprintf(fp, "%d\t%d\t%.2f\n", i + 1, items[i].weight, items[i].value);
        }
    }
}

int main() {
    FILE *fp = fopen("knapsack_results.txt", "w");
    if (!fp) {
        printf("无法创建结果文件\n");
        return 1;
    }
    
    printf("0-1背包问题算法性能分析实验\n");
    printf("=============================================================\n");
    printf("算法\t容量\t物品数\t时间(ms)\t总价值\t总重量\t选中物品数\t空间(KB)\n");
    printf("=============================================================\n");
    fflush(stdout);
    
    fprintf(fp, "0-1背包问题算法性能分析实验\n");
    fprintf(fp, "=============================================================\n");
    fprintf(fp, "算法\t容量\t物品数\t时间(ms)\t总价值\t总重量\t选中物品数\t空间(KB)\n");
    fprintf(fp, "=============================================================\n");
    fflush(fp);
    
    int small_item_counts[] = {10, 15, 20};
    int large_item_counts[] = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 
                             20000, 40000, 80000, 160000, 320000};
    int capacities[] = {10000, 100000, 1000000};
    
    int num_small = sizeof(small_item_counts) / sizeof(small_item_counts[0]);
    int num_large = sizeof(large_item_counts) / sizeof(large_item_counts[0]);
    int num_capacities = sizeof(capacities) / sizeof(capacities[0]);
    
    int cap_idx, item_idx;
    
    for (cap_idx = 0; cap_idx < num_capacities; cap_idx++) {
        int capacity = capacities[cap_idx];
        
        for (item_idx = 0; item_idx < num_small; item_idx++) {
            int n = small_item_counts[item_idx];
            Item *items = generate_data(n, 42);
            
            clock_t start = clock();
            Solution sol_brute = brute_force(items, n, capacity);
            clock_t end = clock();
            double time_brute = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_brute = (n * sizeof(int) + n * sizeof(Item)) / 1024.0;
            
            if (n <= 20) {
                fprintf(fp, "\n【蛮力法】容量=%d, 物品数=%d\n", capacity, n);
                print_selected_items(fp, items, sol_brute, n);
                fprintf(fp, "总价值: %.2f, 总重量: %d, 选中物品数: %d\n", 
                        sol_brute.total_value, sol_brute.total_weight, sol_brute.count);
                
                char line[200];
                sprintf(line, "BRUTE\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                        capacity, n, time_brute, 
                        sol_brute.total_value, sol_brute.total_weight, sol_brute.count, space_brute);
                printf("%s", line);
                fprintf(fp, "\n统计信息:\n%s", line);
                fflush(stdout);
                fflush(fp);
            }
            free_solution(sol_brute);
            
            start = clock();
            Solution sol_back = backtracking(items, n, capacity);
            end = clock();
            double time_back = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_back = (n * sizeof(int) * 3 + n * sizeof(Item) * 2) / 1024.0;
            
            if (n <= 30) {
                fprintf(fp, "\n【回溯法】容量=%d, 物品数=%d\n", capacity, n);
                print_selected_items(fp, items, sol_back, n);
                fprintf(fp, "总价值: %.2f, 总重量: %d, 选中物品数: %d\n", 
                        sol_back.total_value, sol_back.total_weight, sol_back.count);
                
                char line[200];
                sprintf(line, "BACK\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                        capacity, n, time_back, 
                        sol_back.total_value, sol_back.total_weight, sol_back.count, space_back);
                printf("%s", line);
                fprintf(fp, "\n统计信息:\n%s", line);
                fflush(stdout);
                fflush(fp);
            }
            free_solution(sol_back);
            
            start = clock();
            Solution sol_dp = dynamic_programming(items, n, capacity);
            end = clock();
            double time_dp = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_dp = ((n + 1) * (capacity + 1) * sizeof(double) + n * sizeof(int) + n * sizeof(Item)) / 1024.0;
            
            if ((long long)n * capacity <= 1000000000) {
                fprintf(fp, "\n【动态规划】容量=%d, 物品数=%d\n", capacity, n);
                print_selected_items(fp, items, sol_dp, n);
                fprintf(fp, "总价值: %.2f, 总重量: %d, 选中物品数: %d\n", 
                        sol_dp.total_value, sol_dp.total_weight, sol_dp.count);
                
                char line[200];
                sprintf(line, "DP\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                        capacity, n, time_dp, 
                        sol_dp.total_value, sol_dp.total_weight, sol_dp.count, space_dp);
                printf("%s", line);
                fprintf(fp, "\n统计信息:\n%s", line);
                fflush(stdout);
                fflush(fp);
            }
            free_solution(sol_dp);
            
            start = clock();
            Solution sol_greedy = greedy(items, n, capacity);
            end = clock();
            double time_greedy = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_greedy = (n * sizeof(int) + n * sizeof(Item) * 2) / 1024.0;
            
            fprintf(fp, "\n【贪心法】容量=%d, 物品数=%d\n", capacity, n);
            print_selected_items(fp, items, sol_greedy, n);
            fprintf(fp, "总价值: %.2f, 总重量: %d, 选中物品数: %d\n", 
                    sol_greedy.total_value, sol_greedy.total_weight, sol_greedy.count);
            
            char line_greedy[200];
            sprintf(line_greedy, "GREEDY\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                    capacity, n, time_greedy, 
                    sol_greedy.total_value, sol_greedy.total_weight, sol_greedy.count, space_greedy);
            printf("%s", line_greedy);
            fprintf(fp, "\n统计信息:\n%s", line_greedy);
            fflush(stdout);
            fflush(fp);
            
            free(items);
        }
        
        for (item_idx = 0; item_idx < num_large; item_idx++) {
            int n = large_item_counts[item_idx];
            Item *items = generate_data(n, 42);
            
            Solution sol_brute = brute_force(items, n, capacity);
            free_solution(sol_brute);
            
            Solution sol_back = backtracking(items, n, capacity);
            free_solution(sol_back);
            
            clock_t start = clock();
            Solution sol_dp = dynamic_programming(items, n, capacity);
            clock_t end = clock();
            double time_dp = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_dp = ((long long)(n + 1) * (capacity + 1) * sizeof(double) + n * sizeof(int) + n * sizeof(Item)) / 1024.0;
            
            if ((long long)n * capacity <= 1000000000) {
                char line[200];
                sprintf(line, "DP\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                        capacity, n, time_dp, 
                        sol_dp.total_value, sol_dp.total_weight, sol_dp.count, space_dp);
                printf("%s", line);
                fprintf(fp, "%s", line);
                fflush(stdout);
                fflush(fp);
            }
            free_solution(sol_dp);
            
            start = clock();
            Solution sol_greedy = greedy(items, n, capacity);
            end = clock();
            double time_greedy = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;
            double space_greedy = (n * sizeof(int) + n * sizeof(Item) * 2) / 1024.0;
            
            char line_greedy[200];
            sprintf(line_greedy, "GREEDY\t%d\t%d\t%.2f\t%.2f\t%d\t%d\t%.2f\n", 
                    capacity, n, time_greedy, 
                    sol_greedy.total_value, sol_greedy.total_weight, sol_greedy.count, space_greedy);
            printf("%s", line_greedy);
            fprintf(fp, "%s", line_greedy);
            fflush(stdout);
            fflush(fp);
            
            free(items);
        }
    }
    
    printf("=============================================================\n");
    printf("实验完成\n");
    
    fprintf(fp, "=============================================================\n");
    fprintf(fp, "实验完成\n");
    fclose(fp);
    
    return 0;
}
