## inode 的接口
```c
inode content: abcdef
               012345
pos = 1
char mem[3];
cnt = inode_read(inode, pos, mem, sizeof(mem));

int inode_read(inode_t *this, off_t position, void *memory, int size);
int inode_write(inode_t *this, off_t position, void *memory, int size);
```

## dir 的结构

+ 每个目录都对应一个索引节点
+ 目录由多个目录项构成

```c
typedef struct dir_entry {
    char name[28];
    int ino;
} dir_entry_t;
```

## dir 的接口
```c
extern void dir_cursor_init(dir_cursor_t *this, inode_t *inode);
extern dir_entry_t *dir_cursor_next(dir_cursor_t *this);
extern void dir_cursor_destroy(dir_cursor_t *this);
```

## namei 
```c
int namei_open(const char *path, inode_t **ip);
```

## main.c
+ info->fh 用于存储已经打开的文件

```c
int uxfs_open(const char *path, struct fuse_file_info *info)
{
    log_printf("open %s\n", path);

    inode_t *leaf;
    int err = namei_open(path, &leaf);
    if (err < 0)
        return err;

    info->fh = (intptr_t) leaf;
    return 0;
}
```

+ 在后续调用中，可以使用 info->fh

```c
int uxfs_read(const char *path, char *buf, size_t size, 
              off_t offset, struct fuse_file_info *info)
{
    log_printf("read %s %ld at %d\n", path, size
    /* TODO */
    inode_t *inode = info->fh;
    调用 inode_read()
    return count;
}

int uxfs_write(const char *path, char *buf, size_t size,
               off_t offset, struct fuse_file_info *info)
{
    log_printf("read %s %ld at %d\n", path, size
    /* TODO */
    inode_t *inode = info->fh;
    调用 inode_write()
    return count;
}

int uxfs_readdir(const char *path, void *buf, fuse_fill_dir_t fill,
                  off_t offset, struct fuse_file_info *info)
{
    inode_t *dir = (inode_t *)(intptr_t)(info->fh);
    log_printf("readdir %s\n", path);

    dir_cursor_t dir_cursor;
    dir_cursor_init(&dir_cursor, dir);

    /* TODO */
	dir_cursor_destroy(&dir_cursor);
	return 0;
}
```
