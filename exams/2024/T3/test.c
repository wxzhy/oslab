#include "utils/std.h"
#include "disk.h"
#include "fs.h"
#include "inode.h" 
#include "dir.h"
#include "test.h"

void read_nuaa_txt()
{
    inode_t *inode;
    int error = namei_open("/china/nuaa.txt", &inode);
    assert(error == 0);

    int b0 = inode_map(inode, 0);
    int b1 = inode_map(inode, 1);
    void *block0 = disk_seek_block(b0);
    void *block1 = disk_seek_block(b1);

    write(1, block0 + 507, 5);
    write(1, block1 + 0, 5);
}
