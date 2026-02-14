#include "fs_bitmap.h"
#include "fs_alloc.h"

int fs_block_alloc(uint32_t *block_no)
{
    return fs_bitmap_alloc(block_no);
}

int fs_block_free(uint32_t block_no)
{
    return fs_bitmap_free(block_no);
}
