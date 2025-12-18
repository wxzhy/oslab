#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <pthread.h>
#include "sema.h"

#define CAPACITY 4

struct buff {
    int data[CAPACITY];
    int in;
    int out;

    sema_t mutex;
    sema_t empty;
    sema_t full;
};

struct buff b0, b1, b2, b3;

int buff_is_empty(struct buff *buff)
{
    return buff->in == buff->out;
}

int buff_is_full(struct buff *buff)
{
    return (buff->in + 1) % CAPACITY == buff->out;
}

void buff_init(struct buff *buff)
{
    buff->in = 0;
    buff->out = 0;
    sema_init(&buff->mutex, 1);
    sema_init(&buff->empty, CAPACITY);
    sema_init(&buff->full, 0);
}

// 可能会阻塞
int buff_get_item(struct buff *buff)
{
    sema_wait(&buff->full);
    sema_wait(&buff->mutex);

    int item = buff->data[buff->out];
    buff->out = (buff->out + 1) % CAPACITY;

    sema_signal(&buff->mutex);
    sema_signal(&buff->empty);
    return item;
}

// 可能会阻塞
void buff_put_item(struct buff *buff, int item)
{
    sema_wait(&buff->empty);
    sema_wait(&buff->mutex);

    buff->data[buff->in] = item;
    buff->in = (buff->in + 1) % CAPACITY;

    sema_signal(&buff->mutex);
    sema_signal(&buff->full);
}

// T0 -> b0 -> T1 -> b1 -> T2
// T0 <- b3 <- T1 <- b2 <- T2
void *T0_entry(void *entry)
{
    int item;

    buff_put_item(&b0, 'a');
    item = buff_get_item(&b3);
    printf("item = %c\n", item);
    return NULL;
}

// T0 -> b0 -> T1 -> b1 -> T2
// T0 <- b3 <- T1 <- b2 <- T2
void *T1_entry(void *entry)
{
    int item;

    item = buff_get_item(&b0);
    item = item + 1;
    buff_put_item(&b1, item);

    item = buff_get_item(&b2);
    item = item + 1;
    buff_put_item(&b3, item);
    return NULL;
}

// T0 -> b0 -> T1 -> b1 -> T2
// T0 <- b3 <- T1 <- b2 <- T2
void *T2_entry(void *entry)
{
    int item;
    item = buff_get_item(&b1);
    buff_put_item(&b2, item);
    return NULL;
}

int main()
{
    buff_init(&b0);
    buff_init(&b1);
    buff_init(&b2);
    buff_init(&b3);

    pthread_t T0;
    pthread_create(&T0, NULL, T0_entry, NULL);

    pthread_t T1;
    pthread_create(&T1, NULL, T1_entry, NULL);

    pthread_t T2;
    pthread_create(&T2, NULL, T2_entry, NULL);

    pthread_join(T0, NULL);
    pthread_join(T1, NULL);
    pthread_join(T2, NULL);
    return 0;
}
