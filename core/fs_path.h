#ifndef FS_PATH_H
#define FS_PATH_H

#include <stdint.h>

int fs_lookup_path(const char *path, uint32_t *inode_out);
int fs_parent_path(const char *path, uint32_t *parent_inode, char *name_out);

#endif
