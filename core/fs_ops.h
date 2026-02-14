#ifndef FS_OPS_H
#define FS_OPS_H

int fs_create(const char *path);
int fs_unlink(const char *path);
int fs_mkdir(const char *path);
int fs_rmdir(const char *path);

#endif
