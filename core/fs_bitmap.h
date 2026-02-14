#ifndef FS_BITMAP_H
#define FS_BITMAP_H

#include <stdint.h>

int fs_bitmap_load(void);
int fs_bitmap_flush(void);

int fs_bitmap_alloc(uint32_t *block_no);
int fs_bitmap_free(uint32_t block_no);

#endif
