#ifndef FS_FILE_H
#define FS_FILE_H

#include <stdint.h>
#include <stddef.h>

int fs_read_file(uint32_t inode_no, void *buf, size_t size, uint32_t offset);
int fs_write_file(uint32_t inode_no, const void *buf, size_t size, uint32_t offset);
int fs_shrink_file(uint32_t inode_no, uint32_t new_size);

#endif
