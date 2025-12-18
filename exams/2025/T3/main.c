#include "utils/std.h"
#include "fs.h"
#include "mkfs.h"
#include "dump.h"
#include "inode.h"
#include "dir.h"
#include "disk.h"
#include "log.h"
#include "test.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        puts("Usage: uxfs disk.bin");
        exit(0);
    }

    char *disk_path = argv[1];
    disk_open(disk_path);
    fs_mount();
    list_dir("/china");
    disk_close();
    return 0;
}
