#ifndef FS_DIR_H
#define FS_DIR_H

#include <stdint.h>

int fs_dir_lookup(uint32_t dir_inode, const char *name, uint32_t *inode_out);
int fs_dir_add(uint32_t dir_inode, const char *name, uint32_t inode_no);
int fs_dir_remove(uint32_t dir_inode, const char *name);

#endif
