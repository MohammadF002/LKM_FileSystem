#ifndef FS_BLOCK_H
#define FS_BLOCK_H

#include <stdint.h>

int block_create(const char *path, uint32_t total_blocks);
int block_open(const char *path);

int block_read(uint32_t block_no, void *buf);
int block_write(uint32_t block_no, const void *buf);

void block_close(void);

#endif
