#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "cmd.h"

void exec_cmd(struct cmd *cmd)
{
    /* 完成此函数 */
    assert(cmd != NULL);
    assert(cmd->argc > 0);
    /* 创建子进程 */
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        exit(1);
    }
    else if (pid == 0)
    {
        /* 子进程执行命令 */
        /* 如果是外部命令, 则调用 execvp 执行 */
        execvp(cmd->argv[0], cmd->argv);
        // 如果 execvp 返回，说明出错了
        perror("execvp");
        exit(1);
    }
    /* 父进程等待子进程结束 */
    int status;
    if (waitpid(pid, &status, 0) < 0)
    {
        perror("waitpid");
        exit(1);
    }
    // perror("exec");
    exit(0);
}

int builtin_cmd(struct cmd *cmd)
{   
    if (cmd == NULL|| cmd->argc == 0)
    {
        fprintf(stderr, "builtin_cmd: cmd is NULL\n");
        return 1; // 如果 cmd 为空, 返回 1
    }
    assert(cmd != NULL);
    assert(cmd->argc > 0);
    /* 实现 cd 命令, 返回 1 */
    if (strcmp(cmd->argv[0], "cd") == 0)
    {
        if (cmd->argc < 2)
        {
            fprintf(stderr, "cd: missing argument\n");
            return 1;
        }
        if (chdir(cmd->argv[1]) < 0)
        {
            perror("cd");
            return 1;
        }
        return 1; // 表示是内置命令
    }
    /* 实现 pwd 命令, 返回 1 */
    if (strcmp(cmd->argv[0], "pwd") == 0)
    {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL)
        {
            printf("%s\n", cwd);
        }
        else
        {
            perror("pwd");
        }
        return 1; // 表示是内置命令
    }
    /* 实现 exit 命令, 返回 1 */
    if (strcmp(cmd->argv[0], "exit") == 0)
    {
        exit(0); // 直接退出程序
    }
    /* 如果不是内置命令, 返回 0 */
    return 0;
}
