#ifndef FS_INODE_H
#define FS_INODE_H

#include <stdint.h>
#include "fs_types.h"

int fs_inode_read(uint32_t inode_no, fs_inode_t *inode);
int fs_inode_write(uint32_t inode_no, const fs_inode_t *inode);

int fs_inode_alloc(uint32_t *inode_no);
int fs_inode_free(uint32_t inode_no);

#endif
