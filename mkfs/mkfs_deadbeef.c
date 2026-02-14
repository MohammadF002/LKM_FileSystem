#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../core/fs_types.h"
#include "../core/fs_block.h"
#include "../core/fs_super.h"

int main(int argc, char **argv)
{
    if (argc != 2) {
        printf("usage: mkfs.deadbeef <image>\n");
        return 1;
    }

    if (block_create(argv[1], FS_TOTAL_BLOCKS) != 0) {
        printf("cannot create image\n");
        return 1;
    }

    fs_superblock_t sb;
    memset(&sb, 0, sizeof(sb));

    sb.magic = FS_MAGIC;

    sb.total_blocks = FS_TOTAL_BLOCKS;

    sb.bitmap_start = 1;
    sb.bitmap_blocks = FS_BITMAP_BLOCKS;

    sb.inode_start = sb.bitmap_start + sb.bitmap_blocks;

    sb.inode_blocks =
        (FS_INODE_COUNT * sizeof(fs_inode_t) + FS_BLOCK_SIZE - 1)
        / FS_BLOCK_SIZE;

    sb.data_start = sb.inode_start + sb.inode_blocks;

    sb.free_blocks = sb.total_blocks - sb.data_start;

    if (fs_super_write(&sb) != 1) {
        printf("failed writing superblock\n");
        return 1;
    }

    printf("deadbeef filesystem created (40MB)\n");
    printf("total blocks: %u\n", sb.total_blocks);
    printf("data starts at block: %u\n", sb.data_start);

    block_close();
    return 0;
}
