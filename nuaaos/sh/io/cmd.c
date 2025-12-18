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
    /* 执行 cmd 定义的 shell 命令 */
    assert(cmd != NULL);
    assert(cmd->argc > 0);
    /* 如果是内置命令, 则调用 builtin_cmd */
    if (builtin_cmd(cmd))
    {
        exit(0);
    }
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
        /* 在此重定向输入 */
        if (cmd->input)
        {
            int fd_in = open(cmd->input, O_RDONLY);
            if (fd_in < 0)
            {
                perror("open input file");
                exit(1);
            }
            if (dup2(fd_in, STDIN_FILENO) < 0)
            {
                perror("dup2 input");
                close(fd_in);
                exit(1);
            }
            close(fd_in);
        }
        /* 在此重定向输出 */
        if (cmd->output)
        {
            int fd_out = open(cmd->output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd_out < 0)
            {
                perror("open output file");
                exit(1);
            }
            if (dup2(fd_out, STDOUT_FILENO) < 0)
            {
                perror("dup2 output");
                close(fd_out);
                exit(1);
            }
            close(fd_out);
        }
        /* 完成此函数 */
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
    if (cmd == NULL || cmd->argc == 0)
    {
        fprintf(stderr, "builtin_cmd: cmd is NULL\n");
        return 1; // 如果 cmd 为空, 返回 1
    }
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
        return 1; // 返回 1 表示命令已被处理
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
        return 1;
    }
    /* 实现 exit 命令, 返回 1 */
    if (strcmp(cmd->argv[0], "exit") == 0)
    {
        exit(0);
    }
    return 0;
}
