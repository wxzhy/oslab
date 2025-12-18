/*主线程创建两个辅助线程
辅助线程1使用选择排序算法对数组的前半部分排序
辅助线程2使用选择排序算法对数组的后半部分排序
主线程等待辅助线程运行結束后, 使用归并排序算法归并子线程的计算结果
本题要求 1: 使用线程参数，消除程序中的代码重复
本题要求 2: 不能使用全局变量存储线程返回值*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *array;
    int size;
} ThreadData;

void *selection_sort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int *array = data->array;
    int size = data->size;

    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        int temp = array[i];
        array[i] = array[min_idx];
        array[min_idx] = temp;
    }

    return NULL;
}

void merge(int *array, int mid, int size) {
    int *temp = malloc(size * sizeof(int));
    int i = 0, j = mid, k = 0;

    while (i < mid && j < size) {
        if (array[i] < array[j]) {
            temp[k++] = array[i++];
        } else {
            temp[k++] = array[j++];
        }
    }

    while (i < mid) {
        temp[k++] = array[i++];
    }

    while (j < size) {
        temp[k++] = array[j++];
    }

    for (i = 0; i < size; i++) {
        array[i] = temp[i];
    }

    free(temp);
}

void parallel_sort(int *array, int size) {
    if (size <= 1) return;

    int mid = size / 2;
    pthread_t threads[2];
    ThreadData thread_data[2];

    // Prepare thread data
    thread_data[0].array = array;
    thread_data[0].size = mid;
    thread_data[1].array = array + mid;
    thread_data[1].size = size - mid;

    // Sort the first half
    pthread_create(&threads[0], NULL, selection_sort, &thread_data[0]);

    // Sort the second half
    pthread_create(&threads[1], NULL, selection_sort, &thread_data[1]);

    // Wait for both threads to finish
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    // Merge the two halves
    merge(array, mid, size);
}

int main() {
    int array[8] = {3, 1, 2, 4, 5, 6, 7, 0};
    parallel_sort(array, 8);
    int i;
    for (i = 0; i < 8; i++)
        printf("%d\n", array[i]);
    return 0;
}