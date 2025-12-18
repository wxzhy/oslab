// 实现并行的 grep，功能和串行的 grep 相同
// 基于多线程和任务队列
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_QUEUE_SIZE 100
#define THREAD_NUM 4 // 可根据实际情况调整线程数

typedef struct
{
    char path[300];
    char target[256];
} Task;

typedef struct
{
    Task tasks[MAX_QUEUE_SIZE];
    int front, rear;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} TaskQueue;

TaskQueue queue;

void grep_dir(char *path, char *target);
void grep_file(char *path, char *target);

void enqueue(Task task)
{
    pthread_mutex_lock(&queue.mutex);
    while ((queue.rear + 1) % MAX_QUEUE_SIZE == queue.front)
    {
        pthread_cond_wait(&queue.cond, &queue.mutex);
    }
    queue.tasks[queue.rear] = task;
    queue.rear = (queue.rear + 1) % MAX_QUEUE_SIZE;
    pthread_cond_signal(&queue.cond);
    pthread_mutex_unlock(&queue.mutex);
}

volatile int done = 0; // 标记任务分发是否完成

void init_queue()
{
    queue.front = queue.rear = 0;
    pthread_mutex_init(&queue.mutex, NULL);
    pthread_cond_init(&queue.cond, NULL);
}

void destroy_queue()
{
    pthread_mutex_destroy(&queue.mutex);
    pthread_cond_destroy(&queue.cond);
}

Task dequeue()
{
    pthread_mutex_lock(&queue.mutex);
    while (queue.front == queue.rear && !done)
    {
        pthread_cond_wait(&queue.cond, &queue.mutex);
    }
    if (queue.front == queue.rear && done)
    {
        pthread_mutex_unlock(&queue.mutex);
        Task t;
        t.path[0] = 0; // 作为结束信号
        return t;
    }
    Task task = queue.tasks[queue.front];
    queue.front = (queue.front + 1) % MAX_QUEUE_SIZE;
    pthread_cond_signal(&queue.cond);
    pthread_mutex_unlock(&queue.mutex);
    return task;
}

void *worker(void *arg)
{
    while (1)
    {
        Task task = dequeue();
        if (task.path[0] == 0)
            break; // 结束信号
        FILE *file = fopen(task.path, "r");
        if (!file)
            continue;

        char line[256];
        while (fgets(line, sizeof(line), file))
        {
            if (strstr(line, task.target))
            {
                printf("%s:%s", task.path, line);
            }
        }
        fclose(file);
    }
    return NULL;
}

void grep_file(char *path, char *target)
{
    Task task;
    strcpy(task.path, path);
    strcpy(task.target, target);
    enqueue(task);
}

void grep_dir(char *path, char *target)
{
    DIR *dir = opendir(path);
    if (!dir)
        return;

    struct dirent *entry;
    while ((entry = readdir(dir)))
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char sub_path[300];
        sprintf(sub_path, "%s/%s", path, entry->d_name);

        if (entry->d_type == DT_DIR)
        {
            grep_dir(sub_path, target);
        }
        else if (entry->d_type == DT_REG)
        {
            grep_file(sub_path, target);
        }
    }
    closedir(dir);
}

void usage()
{
    puts("Usage:");
    puts(" pgrep string path");
    puts(" pgrep -r string path");
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        usage();
        return 1;
    }
    char *string = argv[argc - 2];
    char *path = argv[argc - 1];
    init_queue();

    pthread_t threads[THREAD_NUM];
    for (int i = 0; i < THREAD_NUM; ++i)
        pthread_create(&threads[i], NULL, worker, NULL);

    if (strcmp(argv[1], "-r") == 0)
    {
        grep_dir(path, string);
    }
    else
    {
        grep_file(path, string);
    }

    // 通知所有线程任务已分发完毕
    pthread_mutex_lock(&queue.mutex);
    done = 1;
    pthread_cond_broadcast(&queue.cond);
    pthread_mutex_unlock(&queue.mutex);

    for (int i = 0; i < THREAD_NUM; ++i)
        pthread_join(threads[i], NULL);

    destroy_queue();
    return 0;
}
