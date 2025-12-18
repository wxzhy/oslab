/*系统中有3个线程：生产者、计算者、消费者
系统中有2个容量为4的缓冲区：buffer1、buffer2
生产者生产'a'、'b'、'c'、‘d'、'e'、'f'、'g'、'h'八个字符，放入到buffer1
计算者从buffer1取出字符，将小写字符转换为大写字符，放入到buffer2
消费者从buffer2取出字符，将其打印到屏幕上*/
// 功能和前面的实验相同，使用信号量解决

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <ctype.h>
#include <windows.h> // 用于Sleep

#define BUFFER_SIZE 4
#define ITEM_COUNT 8

char buffer1[BUFFER_SIZE];
char buffer2[BUFFER_SIZE];
int in1 = 0, out1 = 0;
int in2 = 0, out2 = 0;

sem_t empty1, full1, mutex1;
sem_t empty2, full2, mutex2;

char items[ITEM_COUNT] = {'a','b','c','d','e','f','g','h'};

void* producer(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        sem_wait(&empty1);
        sem_wait(&mutex1);

        buffer1[in1] = items[i];
        // printf("生产者生产: %c\n", items[i]);
        in1 = (in1 + 1) % BUFFER_SIZE;

        sem_post(&mutex1);
        sem_post(&full1);
    }
    pthread_exit(NULL);
}

void* calculator(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        sem_wait(&full1);
        sem_wait(&mutex1);

        char item = buffer1[out1];
        out1 = (out1 + 1) % BUFFER_SIZE;

        sem_post(&mutex1);
        sem_post(&empty1);

        // 转换为大写
        char upper = toupper(item);

        sem_wait(&empty2);
        sem_wait(&mutex2);

        buffer2[in2] = upper;
        // printf("计算者转换: %c -> %c\n", item, upper);
        in2 = (in2 + 1) % BUFFER_SIZE;

        sem_post(&mutex2);
        sem_post(&full2);
    }
    pthread_exit(NULL);
}

void* consumer(void* arg) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        sem_wait(&full2);
        sem_wait(&mutex2);

        char item = buffer2[out2];
        out2 = (out2 + 1) % BUFFER_SIZE;

        sem_post(&mutex2);
        sem_post(&empty2);

        // printf("消费者消费: %c\n", item);
        printf("%c\n", item); // 打印到屏幕上
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t tid1, tid2, tid3;

    sem_init(&empty1, 0, BUFFER_SIZE);
    sem_init(&full1, 0, 0);
    sem_init(&mutex1, 0, 1);

    sem_init(&empty2, 0, BUFFER_SIZE);
    sem_init(&full2, 0, 0);
    sem_init(&mutex2, 0, 1);

    pthread_create(&tid1, NULL, producer, NULL);
    pthread_create(&tid2, NULL, calculator, NULL);
    pthread_create(&tid3, NULL, consumer, NULL);

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    pthread_join(tid3, NULL);

    sem_destroy(&empty1);
    sem_destroy(&full1);
    sem_destroy(&mutex1);

    sem_destroy(&empty2);
    sem_destroy(&full2);
    sem_destroy(&mutex2);

    return 0;
}