// sno: 304570
// name: zhangsan
// abc

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void produce(int a[2])
{
    int i;
    for (i = 0; i < 4; i++) {
        char buf = 'a' + i;
        write(1, &buf, 1);
    }
}

void consume(int b[2])
{
    int i;
    for (i = 0; i < 4; i++) {
        char buf;
        read(0, &buf, 1);
        printf("consume %c\n", buf);
    }
}

int main()
{
    int a[2];
    pipe(a);

    int b[2];
    pipe(b);
    
    pid_t pid1 = fork();
    if (pid1 == 0) {
        // Producer 子进程
        close(a[0]); // 只用写端
        dup2(a[1], 1); // 标准输出重定向到 a[1]
        close(a[1]);
        close(b[0]);
        close(b[1]);
        produce(a);
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // Consumer 子进程
        close(b[1]); // 只用读端
        dup2(b[0], 0); // 标准输入重定向到 b[0]
        close(b[0]);
        close(a[0]);
        close(a[1]);
        consume(b);
        exit(0);
    }

    // Computer 主进程
    close(a[1]); // 只用读端
    close(b[0]); // 只用写端
    dup2(a[0], 0); // 标准输入重定向到 a[0]
    dup2(b[1], 1); // 标准输出重定向到 b[1]
    close(a[0]);
    close(b[1]);

    int i;
    for (i = 0; i < 4; i++) {
        char buf;
        read(0, &buf, 1);
        buf++;
        write(1, &buf, 1);
    }

    return 0;
}
