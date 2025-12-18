#include <stdio.h>
#include <unistd.h>

void bad0()
{
    int fd[2];
    pid_t pid;

    pipe(fd);
    pid = fork();
    if (pid == 0) {
        write(fd[1], "abc\n", 4);
        close(fd[1]);
    } else {
        char buff[1];
        int count;
        while (1) {
            count = read(fd[0], buff, sizeof(buff));
            if (count == 0)
                break;
            write(1, buff, count);
        }
        close(fd[0]);
    }
}

void bad1()
{
    int fd[2];
    pid_t pid;

    pipe(fd);
    pid = fork();
    if (pid == 0) {
        write(fd[1], "abc\n", 4);
        close(fd[0]);  // 应该提早关闭
        close(fd[1]);
    } else {
        char buff[1];
        int count;
        while (1) {
            count = read(fd[0], buff, sizeof(buff));
            if (count == 0)
                break;
            write(1, buff, count);
        }
        close(fd[0]);
        close(fd[1]); // 应该提早关闭
    }
}

void good()
{
    int fd[2];
    pid_t pid;

    pipe(fd);
    pid = fork();
    if (pid == 0) {
        close(fd[0]);  // attentison
        write(fd[1], "abc\n", 4);
        close(fd[1]);
    } else {
        close(fd[1]);  // attentison
        char buff[1];
        int count;
        while (1) {
            count = read(fd[0], buff, sizeof(buff));
            if (count == 0)
                break;
            write(1, buff, count);
        }
        close(fd[0]);
    }
}

int main()
{
    bad1();
    return 0;
}
