/*
 * 0-1背包算法实验程序
 * 包含：蛮力法、动态规划法、贪心法、回溯法
 * 编译命令：gcc -o knapsack knapsack.c -lm
 * 运行命令：./knapsack
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 背包问题结构体
typedef struct {
    int weight;
    double value;
    double ratio;
    int index;
} Item;

// 生成背包物品
void generate_items(Item *items, int n) {
    for (int i = 0; i < n; i++) {
        items[i].weight = rand() % 100 + 1;  // 1~100
        items[i].value = (rand() % 901 + 100) + (rand() % 100) / 100.0;  // 100~1000，两位小数
        items[i].ratio = items[i].value / items[i].weight;
        items[i].index = i + 1;
    }
}

// ==================== 蛮力法 ====================
double brute_force_knapsack(Item *items, int n, int capacity, int *selected) {
    double max_value = 0;
    int best_mask = 0;
    
    // 对于大规模数据，蛮力法不实际执行，直接返回
    if (n > 20) {
        for (int i = 0; i < n; i++) selected[i] = 0;
        return 0;
    }
    
    for (int mask = 0; mask < (1 << n); mask++) {
        int total_weight = 0;
        double total_value = 0;
        
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                total_weight += items[i].weight;
                total_value += items[i].value;
            }
        }
        
        if (total_weight <= capacity && total_value > max_value) {
            max_value = total_value;
            best_mask = mask;
        }
    }
    
    for (int i = 0; i < n; i++) {
        selected[i] = (best_mask & (1 << i)) ? 1 : 0;
    }
    
    return max_value;
}

// ==================== 动态规划法 ====================
double dp_knapsack(Item *items, int n, int capacity, int *selected) {
    // 使用一维数组优化空间
    double *dp = (double*)malloc((capacity + 1) * sizeof(double));
    int **take = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        take[i] = (int*)malloc((capacity + 1) * sizeof(int));
        memset(take[i], 0, (capacity + 1) * sizeof(int));
    }
    
    for (int i = 0; i <= capacity; i++) dp[i] = 0;
    
    for (int i = 1; i <= n; i++) {
        for (int w = capacity; w >= 0; w--) {
            if (items[i - 1].weight <= w) {
                if (dp[w - items[i - 1].weight] + items[i - 1].value > dp[w]) {
                    dp[w] = dp[w - items[i - 1].weight] + items[i - 1].value;
                    take[i][w] = 1;
                }
            }
        }
    }
    
    // 回溯找选中物品
    int w = capacity;
    for (int i = n; i >= 1; i--) {
        if (take[i][w]) {
            selected[i - 1] = 1;
            w -= items[i - 1].weight;
        } else {
            selected[i - 1] = 0;
        }
    }
    
    double result = dp[capacity];
    free(dp);
    for (int i = 0; i <= n; i++) free(take[i]);
    free(take);
    
    return result;
}

// ==================== 贪心法 ====================
int compare_ratio(const void *a, const void *b) {
    Item *itemA = (Item*)a;
    Item *itemB = (Item*)b;
    if (itemB->ratio > itemA->ratio) return 1;
    if (itemB->ratio < itemA->ratio) return -1;
    return 0;
}

double greedy_knapsack(Item *items, int n, int capacity, int *selected) {
    Item *sorted_items = (Item*)malloc(n * sizeof(Item));
    memcpy(sorted_items, items, n * sizeof(Item));
    qsort(sorted_items, n, sizeof(Item), compare_ratio);
    
    int remaining = capacity;
    double total_value = 0;
    
    for (int i = 0; i < n; i++) {
        selected[i] = 0;
    }
    
    for (int i = 0; i < n; i++) {
        if (sorted_items[i].weight <= remaining) {
            selected[sorted_items[i].index - 1] = 1;
            remaining -= sorted_items[i].weight;
            total_value += sorted_items[i].value;
        }
    }
    
    free(sorted_items);
    return total_value;
}

// ==================== 回溯法 ====================
double backtrack_max_value = 0;
int *backtrack_best = NULL;

void backtrack_knapsack_recursive(Item *items, int n, int capacity, int index, 
                                  int current_weight, double current_value, int *selected) {
    if (index == n) {
        if (current_value > backtrack_max_value) {
            backtrack_max_value = current_value;
            memcpy(backtrack_best, selected, n * sizeof(int));
        }
        return;
    }
    
    // 剪枝：如果当前价值 + 剩余所有物品价值 <= 当前最大值，剪枝
    double remaining_potential = current_value;
    for (int i = index; i < n; i++) {
        remaining_potential += items[i].value;
    }
    if (remaining_potential <= backtrack_max_value) return;
    
    // 不选当前物品
    selected[index] = 0;
    backtrack_knapsack_recursive(items, n, capacity, index + 1, current_weight, current_value, selected);
    
    // 选当前物品（如果容量允许）
    if (current_weight + items[index].weight <= capacity) {
        selected[index] = 1;
        backtrack_knapsack_recursive(items, n, capacity, index + 1, 
                                     current_weight + items[index].weight, 
                                     current_value + items[index].value, selected);
    }
}

double backtrack_knapsack(Item *items, int n, int capacity, int *selected) {
    // 对于大规模数据，回溯法不实际执行
    if (n > 50) {
        for (int i = 0; i < n; i++) selected[i] = 0;
        return 0;
    }
    
    backtrack_max_value = 0;
    backtrack_best = (int*)malloc(n * sizeof(int));
    int *temp_selected = (int*)malloc(n * sizeof(int));
    
    // 按价值密度排序以提高剪枝效率
    Item *sorted_items = (Item*)malloc(n * sizeof(Item));
    memcpy(sorted_items, items, n * sizeof(Item));
    qsort(sorted_items, n, sizeof(Item), compare_ratio);
    
    backtrack_knapsack_recursive(sorted_items, n, capacity, 0, 0, 0, temp_selected);
    
    // 映射回原始索引
    for (int i = 0; i < n; i++) selected[i] = 0;
    for (int i = 0; i < n; i++) {
        if (temp_selected[i]) {
            selected[sorted_items[i].index - 1] = 1;
        }
    }
    
    free(temp_selected);
    free(backtrack_best);
    free(sorted_items);
    
    return backtrack_max_value;
}

// ==================== 算法正确性验证 ====================
void verify_algorithms() {
    printf("========== 背包算法正确性验证 ==========\n\n");
    
    printf("示例数据：\n");
    printf("  背包容量: 10\n");
    printf("  物品重量: [2, 2, 6, 5, 4]\n");
    printf("  物品价值: [6, 3, 5, 4, 6]\n\n");
    
    Item test_items[5] = {
        {2, 6, 3.0, 1},
        {2, 3, 1.5, 2},
        {6, 5, 0.83, 3},
        {5, 4, 0.8, 4},
        {4, 6, 1.5, 5}
    };
    int selected[5];
    
    double dp_val = dp_knapsack(test_items, 5, 10, selected);
    printf("动态规划法:\n");
    printf("  最大价值: %.2f\n", dp_val);
    printf("  选中物品: ");
    for (int i = 0; i < 5; i++) {
        if (selected[i]) printf("%d ", i + 1);
    }
    printf("\n\n");
    
    double greedy_val = greedy_knapsack(test_items, 5, 10, selected);
    printf("贪心法:\n");
    printf("  最大价值: %.2f\n", greedy_val);
    printf("  选中物品: ");
    for (int i = 0; i < 5; i++) {
        if (selected[i]) printf("%d ", i + 1);
    }
    printf("\n\n");
}

// ==================== 性能测试 ====================
void test_knapsack_algorithms() {
    printf("========== 0-1背包算法性能测试 ==========\n\n");
    
    int item_counts[] = {100, 200, 500, 1000, 2000, 3000, 5000};
    int capacities[] = {1000, 5000, 10000};
    int num_counts = sizeof(item_counts) / sizeof(item_counts[0]);
    int num_caps = sizeof(capacities) / sizeof(capacities[0]);
    
    FILE *fp = fopen("knapsack_results.csv", "w");
    FILE *data_fp = fopen("knapsack_items_1000.csv", "w");
    fprintf(fp, "物品数量,背包容量,动态规划时间(ms),贪心时间(ms),动态规划价值,贪心价值\n");
    fprintf(data_fp, "物品编号,物品重量,物品价值\n");
    
    // 保存1000个物品的数据
    Item items_1000[1000];
    generate_items(items_1000, 1000);
    for (int i = 0; i < 1000; i++) {
        fprintf(data_fp, "%d,%d,%.2f\n", i + 1, items_1000[i].weight, items_1000[i].value);
    }
    fclose(data_fp);
    printf("1000个物品数据已保存到 knapsack_items_1000.csv\n\n");
    
    for (int c = 0; c < num_caps; c++) {
        int capacity = capacities[c];
        printf("背包容量: %d\n", capacity);
        
        for (int s = 0; s < num_counts; s++) {
            int n = item_counts[s];
            Item *items = (Item*)malloc(n * sizeof(Item));
            int *selected = (int*)malloc(n * sizeof(int));
            
            generate_items(items, n);
            
            printf("  物品数量: %d\n", n);
            
            // 动态规划法
            clock_t start = clock();
            double dp_value = dp_knapsack(items, n, capacity, selected);
            clock_t end = clock();
            double dp_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("    动态规划法: 价值=%.2f, 时间=%.2fms\n", dp_value, dp_time);
            
            // 贪心法
            start = clock();
            double greedy_value = greedy_knapsack(items, n, capacity, selected);
            end = clock();
            double greedy_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("    贪心法: 价值=%.2f, 时间=%.2fms\n", greedy_value, greedy_time);
            
            fprintf(fp, "%d,%d,%.2f,%.2f,%.2f,%.2f\n", 
                    n, capacity, dp_time, greedy_time, dp_value, greedy_value);
            
            free(items);
            free(selected);
        }
        printf("\n");
    }
    
    fclose(fp);
    printf("背包结果已保存到 knapsack_results.csv\n\n");
}

// ==================== 主函数 ====================
int main() {
    srand(time(NULL));
    
    printf("========================================\n");
    printf("      0-1背包算法实验程序\n");
    printf("========================================\n\n");
    
    verify_algorithms();
    test_knapsack_algorithms();
    
    printf("========== 实验完成 ==========\n");
    printf("所有数据文件已生成！\n");
    
    return 0;
}
