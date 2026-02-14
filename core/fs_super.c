#include <string.h>
#include "fs_types.h"
#include "fs_block.h"
#include "fs_super.h"

int fs_super_write(const fs_superblock_t *sb)
{
    char block[FS_BLOCK_SIZE];
    memset(block, 0, FS_BLOCK_SIZE);
    memcpy(block, sb, sizeof(fs_superblock_t));

    return block_write(0, block);
}

int fs_super_read(fs_superblock_t *sb)
{
    char block[FS_BLOCK_SIZE];

    if (block_read(0, block) != 1)
        return -1;

    memcpy(sb, block, sizeof(fs_superblock_t));

    if (sb->magic != FS_MAGIC)
        return -1;

    return 0;
}
