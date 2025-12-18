#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void produce(int a[2])
{
    dup2(a[1], 1);

    int i;
    for (i = 0; i < 4; i++) {
        char buf = 'a' + i;
        write(1, &buf, 1);
    }
}

void consume(int b[2])
{
    dup2(b[0], 0);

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

    pid_t pid_p = fork();
    if (pid_p == 0) {
        close(a[0]);
        produce(a);
        exit(0);
    }
    close(a[1]);

    int b[2];
    pipe(b);

    pid_t pid_c = fork();
    if (pid_c == 0) {
        close(b[1]);
        consume(b);
        exit(0);
    }
    close(b[0]);

    dup2(a[0], 0);
    dup2(b[1], 1);

    int i;
    for (i = 0; i < 4; i++) {
        char buf;
        read(0, &buf, 1);
        buf++;
        write(1, &buf, 1);
    }
    return 0;
}
