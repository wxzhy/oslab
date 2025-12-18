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
}
