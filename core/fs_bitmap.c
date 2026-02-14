#include <string.h>
#include <stdio.h>
#include "fs_types.h"
#include "fs_block.h"
#include "fs_super.h"
#include "fs_bitmap.h"

static uint8_t bitmap[FS_BLOCK_SIZE];
static fs_superblock_t super;

int fs_bitmap_load(void)
{
    if (fs_super_read(&super) != 0)
        return -1;

    if (block_read(super.bitmap_start, bitmap) != 1)
        return -1;

    return 0;
}

int fs_bitmap_flush(void)
{
    return block_write(super.bitmap_start, bitmap);
}

static void set_bit(uint32_t bit)
{
    bitmap[bit / 8] |= (1 << (bit % 8));
}

static void clear_bit(uint32_t bit)
{
    bitmap[bit / 8] &= ~(1 << (bit % 8));
}

static int test_bit(uint32_t bit)
{
    return bitmap[bit / 8] & (1 << (bit % 8));
}

int fs_bitmap_alloc(uint32_t *block_no)
{
    for (uint32_t i = super.data_start; i < super.total_blocks; i++) {
        if (!test_bit(i)) {
            set_bit(i);
            super.free_blocks--;
            fs_super_write(&super);
            fs_bitmap_flush();
            *block_no = i;
            return 0;
        }
    }
    return -1;
}

int fs_bitmap_free(uint32_t block_no)
{
    if (block_no < super.data_start)
        return -1;

    clear_bit(block_no);
    super.free_blocks++;
    fs_super_write(&super);
    fs_bitmap_flush();
    return 0;
}
