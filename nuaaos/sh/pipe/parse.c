#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "parse.h"

void parse_cmd(char *line, struct cmd *cmd)
{
    cmd->argc = 0;
    cmd->input = NULL;
    cmd->output = NULL;

    /* 使用 strtok 完成此函数 */
    /* 完成此函数，要处理 > < 的情况 */
    char *token = strtok(line, " ");
    while (token != NULL) {
        if (strcmp(token, ">") == 0) {
            token = strtok(NULL, " ");
            cmd->output = token;
        } else if (strcmp(token, "<") == 0) {
            token = strtok(NULL, " ");
            cmd->input = token;
        } else {
            cmd->argv[cmd->argc++] = token;
        }
        token = strtok(NULL, " ");
    }

    cmd->argv[cmd->argc] = NULL;
}

void dump_cmd(struct cmd *cmd)
{
    printf("argc = %d\n", cmd->argc);
    int i;
    for (i = 0; i < cmd->argc; i++) {
        printf("argv[%d] = (%s)\n", i, cmd->argv[i]);
    }

    char *input = cmd->input ? cmd->input : "NULL";
    printf("input = (%s)\n", input);

    char *output = cmd->output ? cmd->output : "NULL";
    printf("output = (%s)\n", output);
}

int parse_pipe_cmd(char *line, struct cmd *cmdv)
{
    /* 使用 strtok_r 完成此函数 */
    char *saveptr;
    char *token = strtok_r(line, "|", &saveptr);
    int cmdc = 0;
    while (token != NULL && cmdc < MAX_CMDC) {
        parse_cmd(token, &cmdv[cmdc]);
        cmdc++;
        token = strtok_r(NULL, "|", &saveptr);
    }
    return cmdc;
}

void dump_pipe_cmd(int cmdc, struct cmd *cmdv)
{
    int i;

    printf("pipe cmd, cmdc = %d\n", cmdc);
    for (i = 0; i < cmdc; i++) {
        struct cmd *cmd = cmdv + i;
        dump_cmd(cmd);
    }
}
