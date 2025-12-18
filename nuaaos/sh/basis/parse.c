#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "parse.h"

void parse_cmd(char *line, struct cmd *cmd)
{
    cmd->argc = 0;
    
    /* 使用 strtok 完成此函数 */
    char *token = strtok(line, " \n");
    while (token != NULL && cmd->argc < MAX_ARGC) {
        cmd->argv[cmd->argc++] = token;
        token = strtok(NULL, " \n");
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

}
