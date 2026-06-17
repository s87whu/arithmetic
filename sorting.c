/*
 * 排序算法实验程序
 * 包含：冒泡排序、合并排序、快速排序
 * 编译命令：gcc -o sorting sorting.c -lm
 * 运行命令：./sorting
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 全局计数器
long long compare_count = 0;
long long merge_subproblem_count = 0;
long long quick_subproblem_count = 0;

// 初始化子问题计数
void init_subproblem_arrays() {
    merge_subproblem_count = 0;
    quick_subproblem_count = 0;
}

// 记录子问题规模
void record_merge_subproblem(int size) {
    merge_subproblem_count++;
}

void record_quick_subproblem(int size) {
    quick_subproblem_count++;
}

// 释放子问题数组
void free_subproblem_arrays() {
    // 简化版本，无需释放
}

// 生成随机数组
void generate_random_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000000;
    }
}

// 复制数组
void copy_array(int *dest, int *src, int n) {
    memcpy(dest, src, n * sizeof(int));
}

// ==================== 冒泡排序 ====================
long long bubble_sort(int *arr, int n) {
    compare_count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            compare_count++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return compare_count;
}

// ==================== 合并排序 ====================
void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        compare_count++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    
    free(L);
    free(R);
}

void merge_sort_recursive(int *arr, int left, int right) {
    if (left < right) {
        int size = right - left + 1;
        record_merge_subproblem(size);
        
        int mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid);
        merge_sort_recursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

long long merge_sort(int *arr, int n) {
    compare_count = 0;
    merge_sort_recursive(arr, 0, n - 1);
    return compare_count;
}

// ==================== 快速排序 ====================
int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        compare_count++;
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

void quick_sort_recursive(int *arr, int low, int high) {
    if (low < high) {
        int size = high - low + 1;
        record_quick_subproblem(size);
        
        int pi = partition(arr, low, high);
        quick_sort_recursive(arr, low, pi - 1);
        quick_sort_recursive(arr, pi + 1, high);
    }
}

long long quick_sort(int *arr, int n) {
    compare_count = 0;
    quick_sort_recursive(arr, 0, n - 1);
    return compare_count;
}

// ==================== 算法正确性验证 ====================
void verify_algorithms() {
    printf("========== 排序算法正确性验证 ==========\n\n");
    
    int test_arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(test_arr) / sizeof(test_arr[0]);
    int *arr = (int*)malloc(n * sizeof(int));
    
    printf("原始数组: ");
    for (int i = 0; i < n; i++) printf("%d ", test_arr[i]);
    printf("\n\n");
    
    copy_array(arr, test_arr, n);
    bubble_sort(arr, n);
    printf("冒泡排序结果: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    
    copy_array(arr, test_arr, n);
    init_subproblem_arrays();
    merge_sort(arr, n);
    printf("合并排序结果: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    free_subproblem_arrays();
    
    copy_array(arr, test_arr, n);
    quick_sort(arr, n);
    printf("快速排序结果: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");
    
    free(arr);
}

// ==================== 性能测试 ====================
void test_sorting_algorithms() {
    printf("========== 排序算法性能测试 ==========\n\n");
    
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 50000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    FILE *fp = fopen("sorting_results.csv", "w");
    fprintf(fp, "数据规模,冒泡排序比较次数,合并排序比较次数,快速排序比较次数,合并排序子问题数,快速排序子问题数\n");
    
    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *arr = (int*)malloc(n * sizeof(int));
        int *arr_copy = (int*)malloc(n * sizeof(int));
        
        generate_random_array(arr, n);
        
        printf("数据规模: %d\n", n);
        
        // 冒泡排序
        if (n <= 10000) {
            copy_array(arr_copy, arr, n);
            long long bubble_count = bubble_sort(arr_copy, n);
            printf("  冒泡排序比较次数: %lld\n", bubble_count);
            fprintf(fp, "%d,%lld,", n, bubble_count);
        } else {
            fprintf(fp, "%d,N/A,", n);
        }
        
        // 合并排序
        init_subproblem_arrays();
        copy_array(arr_copy, arr, n);
        long long merge_count = merge_sort(arr_copy, n);
        printf("  合并排序比较次数: %lld, 递归子问题数: %lld\n", merge_count, merge_subproblem_count);
        
        // 快速排序
        copy_array(arr_copy, arr, n);
        long long quick_count = quick_sort(arr_copy, n);
        printf("  快速排序比较次数: %lld, 递归子问题数: %lld\n", quick_count, quick_subproblem_count);
        
        fprintf(fp, "%lld,%lld,%lld,%lld\n", merge_count, quick_count, merge_subproblem_count, quick_subproblem_count);
        
        free_subproblem_arrays();
        free(arr);
        free(arr_copy);
        printf("\n");
    }
    
    fclose(fp);
    printf("排序结果已保存到 sorting_results.csv\n\n");
}

// ==================== 主函数 ====================
int main() {
    srand(time(NULL));
    
    printf("========================================\n");
    printf("       排序算法实验程序\n");
    printf("========================================\n\n");
    
    verify_algorithms();
    test_sorting_algorithms();
    
    printf("========== 实验完成 ==========\n");
    printf("所有数据文件已生成！\n");
    
    return 0;
}
