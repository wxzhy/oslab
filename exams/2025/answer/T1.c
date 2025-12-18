// StudentNo:   
// Name: Use Pinyin
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_ARGC 10

struct cmd {
    int argc;
    char *argv[MAX_ARGC];
    char *output;
};

void exec_cmd(struct cmd *cmd)
{
    if (cmd->output) {
        int fd = creat(cmd->output, 0666);
        if (fd < 0) { perror("creat"); exit(1); }
        dup2(fd, 1);
        close(fd);
    }
    execvp(cmd->argv[0], cmd->argv);
    perror("exec");
    exit(0);
}

void exec_pipe_cmd(int cmdc, struct cmd *cmdv)
{
    if (cmdc == 1)
        exec_cmd(&cmdv[0]);

    int fds[2];
    if (pipe(fds) < 0) { perror("pipe"); exit(1); }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        close(fds[0]);
        dup2(fds[1], 1);
        close(fds[1]);
        exec_cmd(&cmdv[0]);
    }
    pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        close(fds[1]);
        dup2(fds[0], 0);
        close(fds[0]);
        exec_cmd(&cmdv[1]);
    }
    close(fds[0]);
    close(fds[1]);
    wait(NULL);
    wait(NULL);
}

int main()
{
    struct cmd cmd0 = {
        2, {"cat", "/etc/passwd", NULL}, NULL
    };

    struct cmd cmd1 = {
        2, {"wc", "-l", NULL}, "log.txt"
    };

    struct cmd cmdv[2] = {
        cmd0, cmd1
    };

    exec_pipe_cmd(2, cmdv);
    return 0;
}
