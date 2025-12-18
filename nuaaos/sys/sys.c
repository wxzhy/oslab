// 实现函数 sys
// 用于执行系统命令 command
// sys 的功能与系统函数 system 相同
// 用进程管理相关系统调用自己实现一遍
// 你的实现要使用 fork/exec/wait 系统调用
// 3个都要用到
// 不能调用系统函数 system 的功能
// 不能调用系统程序 sh 的功能
/*实现提示
把 command 分割为多个单词
保存到 words 数组中
需要使用 strtok 函数
例子
"echo HELLO WORLD";
wordc = 4
char *words[4] = {"echo", "HELLO", "WORLD", NULL};
fork 创建子进程
子进程 execvp(words[0], words)
父进程 wait 子进程结束*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void sys(char *command)
{
    char *words[64]; // 最多 64 个单词
    int wordc = 0;
    char *token = strtok(command, " ");
    while (token != NULL && wordc < 63) {
        words[wordc++] = token;
        token = strtok(NULL, " ");
    }
    words[wordc] = NULL; // 以 NULL 结尾
    pid_t pid = fork(); // 创建子进程
    if (pid < 0) {
        perror("fork failed");
        return;
    } else if (pid == 0) {
        // 子进程
        execvp(words[0], words); // 执行命令
        perror("exec failed"); // 如果 execvp 返回，说明出错了
        _exit(1); // 退出子进程
    } else {
        // 父进程
        int status;
        waitpid(pid, &status, 0); // 等待子进程结束
    }
}

int main()
{
    /* 不要修改 main 函数 */
    puts("---");
    sys("echo HELLO WORLD");
    puts("---");
    sys("ls /");
    puts("---");
    return 0;
}