#include <string.h>
#include "fs_types.h"
#include "fs_block.h"
#include "fs_super.h"
#include "fs_inode.h"

static fs_superblock_t super;

static int load_super(void)
{
    return fs_super_read(&super);
}

int fs_inode_read(uint32_t inode_no, fs_inode_t *inode)
{
    load_super();

    uint32_t inodes_per_block = FS_BLOCK_SIZE / sizeof(fs_inode_t);
    uint32_t block_offset = inode_no / inodes_per_block;
    uint32_t index = inode_no % inodes_per_block;

    uint32_t block_no = super.inode_start + block_offset;

    fs_inode_t block[FS_BLOCK_SIZE / sizeof(fs_inode_t)];

    if (block_read(block_no, block) != 1)
        return -1;

    *inode = block[index];
    return 0;
}

int fs_inode_write(uint32_t inode_no, const fs_inode_t *inode)
{
    load_super();

    uint32_t inodes_per_block = FS_BLOCK_SIZE / sizeof(fs_inode_t);
    uint32_t block_offset = inode_no / inodes_per_block;
    uint32_t index = inode_no % inodes_per_block;

    uint32_t block_no = super.inode_start + block_offset;

    fs_inode_t block[FS_BLOCK_SIZE / sizeof(fs_inode_t)];

    block_read(block_no, block);
    block[index] = *inode;

    return block_write(block_no, block);
}

int fs_inode_alloc(uint32_t *inode_no)
{
    load_super();

    for (uint32_t i = 0; i < FS_INODE_COUNT; i++) {
        fs_inode_t inode;
        fs_inode_read(i, &inode);
        if (inode.links == 0) {
            memset(&inode, 0, sizeof(inode));
            inode.links = 1;
            fs_inode_write(i, &inode);
            *inode_no = i;
            return 0;
        }
    }
    return -1;
}

int fs_inode_free(uint32_t inode_no)
{
    fs_inode_t inode;
    fs_inode_read(inode_no, &inode);

    memset(&inode, 0, sizeof(inode));
    return fs_inode_write(inode_no, &inode);
}
