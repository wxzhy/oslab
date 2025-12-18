/*系统中有3个线程：生产者、计算者、消费者
系统中有2个容量为4的缓冲区：buffer1、buffer2
生产者生产'a'、'b'、'c'、‘d'、'e'、'f'、'g'、'h'八个字符，放入到buffer1
计算者从buffer1取出字符，将小写字符转换为大写字符，放入到buffer2
消费者从buffer2取出字符，将其打印到屏幕上*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <ctype.h>

#define BUFFER_SIZE 4
#define ITEM_COUNT 8

char buffer1[BUFFER_SIZE];
char buffer2[BUFFER_SIZE];
int in1 = 0, out1 = 0, count1 = 0;
int in2 = 0, out2 = 0, count2 = 0;

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full1 = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty1 = PTHREAD_COND_INITIALIZER;

pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full2 = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty2 = PTHREAD_COND_INITIALIZER;

char items[ITEM_COUNT] = {'a','b','c','d','e','f','g','h'};

void* producer(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        pthread_mutex_lock(&mutex1);
        while (count1 == BUFFER_SIZE)
            pthread_cond_wait(&not_full1, &mutex1);

        buffer1[in1] = items[i];
        // printf("生产者生产: %c\n", items[i]);
        in1 = (in1 + 1) % BUFFER_SIZE;
        count1++;

        pthread_cond_signal(&not_empty1);
        pthread_mutex_unlock(&mutex1);

    }
    return NULL;
}

void* calculator(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        // 从buffer1取
        pthread_mutex_lock(&mutex1);
        while (count1 == 0)
            pthread_cond_wait(&not_empty1, &mutex1);

        char item = buffer1[out1];
        out1 = (out1 + 1) % BUFFER_SIZE;
        count1--;

        pthread_cond_signal(&not_full1);
        pthread_mutex_unlock(&mutex1);

        // 转换为大写
        char upper = toupper(item);

        // 放入buffer2
        pthread_mutex_lock(&mutex2);
        while (count2 == BUFFER_SIZE)
            pthread_cond_wait(&not_full2, &mutex2);

        buffer2[in2] = upper;
        // printf("计算者转换: %c -> %c\n", item, upper);
        in2 = (in2 + 1) % BUFFER_SIZE;
        count2++;

        pthread_cond_signal(&not_empty2);
        pthread_mutex_unlock(&mutex2);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        pthread_mutex_lock(&mutex2);
        while (count2 == 0)
            pthread_cond_wait(&not_empty2, &mutex2);

        char item = buffer2[out2];
        out2 = (out2 + 1) % BUFFER_SIZE;
        count2--;

        pthread_cond_signal(&not_full2);
        pthread_mutex_unlock(&mutex2);
        printf("%c\n", item); // 打印字符
        // printf("消费者消费: %c\n", item);
    }
    return NULL;
}

int main() {
    pthread_t tid1, tid2, tid3;

    pthread_create(&tid1, NULL, producer, NULL);
    pthread_create(&tid2, NULL, calculator, NULL);
    pthread_create(&tid3, NULL, consumer, NULL);

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    pthread_join(tid3, NULL);

    return 0;
}
