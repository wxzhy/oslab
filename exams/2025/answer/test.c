// sno: xxx
// name: pinyin

#include "utils/std.h"
#include "disk.h"
#include "fs.h"
#include "inode.h" 
#include "dir.h"
#include "test.h"

// typedef struct dir_entry {
//    char name[28];
//    int ino;
// } dir_entry_t;

void list_dir(char *path)
{
    int error;
    inode_t *dir;

    char buff[1024];
    int bytes;

    dir_entry_t *entry;

    error = namei_open(path, &dir);
    if (error < 0) {
        printf("cannot open %s\n", path);
        return;
    }

    bytes = inode_read(dir, 0, buff, dir->size);
    if (bytes != dir->size) {
        printf("read dir %s error\n", path);
        return;
    }

    for (int i = 0; i < dir->size; i += sizeof(dir_entry_t)) {
        entry = (dir_entry_t *)(buff + i);
        if (entry->ino != FAKE_INO) {
            printf("%s %d\n", entry->name, entry->ino);
        }
    }
}
