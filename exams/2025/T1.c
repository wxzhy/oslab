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
    /* TODO */
    perror("exec");
    exit(0);
}

void exec_pipe_cmd(int cmdc, struct cmd *cmdv)
{
    if (cmdc == 1)
        exec_cmd(&cmdv[0]);

    /* TODO */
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
