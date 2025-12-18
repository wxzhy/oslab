#include "utils/std.h"
#include "utils/typer.h"
#include "disk.h"
#include "fs.h"
#include "inode.h" 
#include "dir.h"
#include "dump.h"

void dump_regular(inode_t *inode)
{
    // 转储文件内容（如果不为空）
    if (inode->size > 0) {
        char *buffer = malloc(inode->size + 1);
        if (buffer) {
            int bytes_read = inode_read(inode, 0, buffer, inode->size);
            if (bytes_read > 0) {
                buffer[bytes_read] = '\0';
                typer_dump("reg %.*s", bytes_read, buffer);
            }
            free(buffer);
        }
    }
}

extern void dump_dir_entry(dir_entry_t *dir_entry);

void dump_dir(inode_t *dir)
{
    typer_dump("dir\n");
    typer_push();

    dir_entry_t *dir_entry;
    dir_cursor_t dir_cursor;
    dir_cursor_init(&dir_cursor, dir);

    // 遍历目录中的所有条目
    while ((dir_entry = dir_cursor_next(&dir_cursor)) != NULL) {
        dump_dir_entry(dir_entry);
    }

    dir_cursor_destroy(&dir_cursor);
    typer_pop();
}

static int is_dot(char *name)
{
    return strcmp(name, ".") == 0 || strcmp(name, "..") == 0;
}

void dump_dir_entry(dir_entry_t *dir_entry)
{
    char *name = dir_entry->name;
    int ino = dir_entry->ino;
    if (ino == FAKE_INO)
        return;

    typer_dump("entry\n");
    typer_push();

    typer_dump("name %s\n", name);
    typer_dump("ino %d\n", ino);

    // 如果不是 . 或 .. 目录，则递归转储
    if (!is_dot(name)) {
        inode_t *inode = fs_seek_inode(ino);
        if (inode) {
            if (inode_is_dir(inode)) {
                dump_dir(inode);
            } else if (inode_is_regular(inode)) {
                dump_regular(inode);
            }
        }
    }

    typer_pop();
}

void dump_uxfs(int argc, char *argv[])
{
    if (argc != 2) {
        puts("Usage: dump.uxfs path");
        return;
    }
    char *path = argv[1];

    fs = disk_open(path);
    fs_dump();

    inode_t *root = fs_seek_inode(ROOT_INO);
    dump_dir(root);

    disk_close();
}
