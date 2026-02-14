#ifndef FS_SUPER_H
#define FS_SUPER_H

#include "fs_types.h"

int fs_super_write(const fs_superblock_t *sb);
int fs_super_read(fs_superblock_t *sb);

#endif
