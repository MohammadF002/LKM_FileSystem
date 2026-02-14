#ifndef FS_ALLOC_H
#define FS_ALLOC_H

#include <stdint.h>

int fs_block_alloc(uint32_t *block_no);
int fs_block_free(uint32_t block_no);

#endif
