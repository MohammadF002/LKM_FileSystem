#include <string.h>

#include "fs_inode.h"
#include "fs_dir.h"
#include "fs_path.h"
#include "fs_file.h"
#include "fs_ops.h"

#define MODE_FILE 1
#define MODE_DIR  2

int fs_create(const char *path)
{
    uint32_t parent;
    char name[64];

    if (fs_parent_path(path, &parent, name) != 0)
        return -1;

    uint32_t inode_no;
    if (fs_inode_alloc(&inode_no) != 0)
        return -1;

    fs_inode_t inode;
    memset(&inode, 0, sizeof(inode));
    inode.mode = MODE_FILE;
    inode.links = 1;

    fs_inode_write(inode_no, &inode);
    return fs_dir_add(parent, name, inode_no);
}

int fs_unlink(const char *path)
{
    uint32_t parent;
    char name[64];

    if (fs_parent_path(path, &parent, name) != 0)
        return -1;

    uint32_t inode_no;
    if (fs_dir_lookup(parent, name, &inode_no) != 0)
        return -1;

    fs_inode_free(inode_no);
    return fs_dir_remove(parent, name);
}

int fs_mkdir(const char *path)
{
    uint32_t parent;
    char name[64];

    if (fs_parent_path(path, &parent, name) != 0)
        return -1;

    uint32_t inode_no;
    if (fs_inode_alloc(&inode_no) != 0)
        return -1;

    fs_inode_t inode;
    memset(&inode, 0, sizeof(inode));
    inode.mode = MODE_DIR;
    inode.links = 1;

    fs_inode_write(inode_no, &inode);

    return fs_dir_add(parent, name, inode_no);
}

int fs_rmdir(const char *path)
{
    return fs_unlink(path);
}
