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
    //执行 cmd 定义的 shell 命令
    if (cmd == NULL || cmd->argc == 0) {
        fprintf(stderr, "exec_cmd: cmd is NULL\n");
        exit(1);
    }
    assert(cmd != NULL);
    assert(cmd->argc > 0);
    //创建子进程
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        //子进程执行命令
        //使用 execvp 执行命令
        execvp(cmd->argv[0], cmd->argv);
        //如果 execvp 返回，说明出错了
        perror("execvp");
        exit(1);
    }
    //父进程等待子进程结束
    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        exit(1);
    }
    // perror("exec");
    exit(0);
}
