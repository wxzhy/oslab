/*莱布尼兹级数公式: 1 - 1/3 + 1/5 - 1/7 + 1/9 - ... = PI/4
主线程创建 1 个辅助线程
主线程计算级数的前半部分
辅助线程计算级数的后半部分
主线程等待辅助线程运行結束后,将前半部分和后半部分相加*/
/*与上一题类似，但本题更加通用化，能适应 N 个核心
主线程创建 N 个辅助线程
每个辅助线程计算一部分任务，并将结果返回
主线程等待 N 个辅助线程运行结束，将所有辅助线程的结果累加
本题要求 1: 使用线程参数，消除程序中的代码重复
本题要求 2: 不能使用全局变量存储线程返回值*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define N 10000000 // 级数的项数
typedef struct {
    int start; // 线程计算的起始项
    int end;   // 线程计算的结束项
    double result; // 线程计算的结果
} ThreadData;

void *calculate_partial_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->start; i < data->end; i++) {
        if (i % 2 == 0) {
            data->result += 1.0 / (2 * i + 1);
        } else {
            data->result -= 1.0 / (2 * i + 1);
        }
    }
    return NULL;
}

int main() {
    int num_threads = 16; // 假设使用 16 个线程
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];
    
    // 每个线程计算的范围
    int range = N / num_threads;
    
    // 创建线程
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start = i * range;
        thread_data[i].end = (i + 1) * range;
        thread_data[i].result = 0.0;
        pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_data[i]);
    }
    
    // 等待所有线程结束
    double total_sum = 0.0;
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].result;
    }
    
    // 合并结果
    double pi = total_sum * 4.0;
    printf("%.7f\n", pi);
    
    return 0;
}