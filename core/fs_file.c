#include <string.h>
#include <stdlib.h>

#include "fs_types.h"
#include "fs_block.h"
#include "fs_inode.h"
#include "fs_alloc.h"
#include "fs_file.h"

static int inode_get_block(fs_inode_t *inode, uint32_t block_index, uint32_t *block_no)
{
    if (block_index < FS_DIRECT_PTRS) {
        *block_no = inode->direct[block_index];
        return 0;
    }

    block_index -= FS_DIRECT_PTRS;

    if (inode->indirect == 0)
        return -1;

    uint32_t indirect_block[FS_BLOCK_SIZE / 4];
    block_read(inode->indirect, indirect_block);

    *block_no = indirect_block[block_index];
    return 0;
}

static int inode_set_block(fs_inode_t *inode, uint32_t block_index, uint32_t block_no)
{
    if (block_index < FS_DIRECT_PTRS) {
        inode->direct[block_index] = block_no;
        return 0;
    }

    block_index -= FS_DIRECT_PTRS;

    if (inode->indirect == 0) {
        if (fs_block_alloc(&inode->indirect) != 0)
            return -1;

        uint8_t zero[FS_BLOCK_SIZE];
        memset(zero, 0, FS_BLOCK_SIZE);
        block_write(inode->indirect, zero);
    }

    uint32_t indirect_block[FS_BLOCK_SIZE / 4];
    block_read(inode->indirect, indirect_block);

    indirect_block[block_index] = block_no;
    block_write(inode->indirect, indirect_block);

    return 0;
}

int fs_read_file(uint32_t inode_no, void *buf, size_t size, uint32_t offset)
{
    fs_inode_t inode;
    if (fs_inode_read(inode_no, &inode) != 0)
        return -1;

    if (offset >= inode.size)
        return 0;

    if (offset + size > inode.size)
        size = inode.size - offset;

    uint8_t *out = buf;
    size_t remaining = size;

    while (remaining > 0) {
        uint32_t block_index = offset / FS_BLOCK_SIZE;
        uint32_t block_offset = offset % FS_BLOCK_SIZE;

        uint32_t block_no;
        if (inode_get_block(&inode, block_index, &block_no) != 0)
            return -1;

        uint8_t block[FS_BLOCK_SIZE];
        block_read(block_no, block);

        size_t to_copy = FS_BLOCK_SIZE - block_offset;
        if (to_copy > remaining)
            to_copy = remaining;

        memcpy(out, block + block_offset, to_copy);

        remaining -= to_copy;
        out += to_copy;
        offset += to_copy;
    }

    return size;
}

int fs_write_file(uint32_t inode_no, const void *buf, size_t size, uint32_t offset)
{
    fs_inode_t inode;
    if (fs_inode_read(inode_no, &inode) != 0)
        return -1;

    const uint8_t *in = buf;
    size_t remaining = size;

    while (remaining > 0) {
        uint32_t block_index = offset / FS_BLOCK_SIZE;
        uint32_t block_offset = offset % FS_BLOCK_SIZE;

        uint32_t block_no;
        if (inode_get_block(&inode, block_index, &block_no) != 0) {
            if (fs_block_alloc(&block_no) != 0)
                return -1;
            inode_set_block(&inode, block_index, block_no);
        }

        uint8_t block[FS_BLOCK_SIZE];
        block_read(block_no, block);

        size_t to_copy = FS_BLOCK_SIZE - block_offset;
        if (to_copy > remaining)
            to_copy = remaining;

        memcpy(block + block_offset, in, to_copy);
        block_write(block_no, block);

        remaining -= to_copy;
        in += to_copy;
        offset += to_copy;
    }

    if (offset > inode.size)
        inode.size = offset;

    fs_inode_write(inode_no, &inode);

    return size;
}

int fs_shrink_file(uint32_t inode_no, uint32_t new_size)
{
    fs_inode_t inode;
    if (fs_inode_read(inode_no, &inode) != 0)
        return -1;

    if (new_size >= inode.size)
        return 0;

    uint32_t old_blocks = (inode.size + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE;
    uint32_t new_blocks = (new_size + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE;

    for (uint32_t i = new_blocks; i < old_blocks; i++) {
        uint32_t block_no;
        if (inode_get_block(&inode, i, &block_no) == 0) {
            fs_block_free(block_no);
            inode_set_block(&inode, i, 0);
        }
    }

    inode.size = new_size;
    fs_inode_write(inode_no, &inode);

    return 0;
}
