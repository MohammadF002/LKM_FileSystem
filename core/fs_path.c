#include <string.h>
#include <stdlib.h>

#include "fs_dir.h"
#include "fs_inode.h"
#include "fs_path.h"

#define ROOT_INODE 0

int fs_lookup_path(const char *path, uint32_t *inode_out)
{
    if (strcmp(path, "/") == 0) {
        *inode_out = ROOT_INODE;
        return 0;
    }

    char tmp[256];
    strncpy(tmp, path, sizeof(tmp));
    tmp[sizeof(tmp)-1] = '\0';

    char *token = strtok(tmp, "/");

    uint32_t current = ROOT_INODE;

    while (token) {
        if (fs_dir_lookup(current, token, &current) != 0)
            return -1;

        token = strtok(NULL, "/");
    }

    *inode_out = current;
    return 0;
}

int fs_parent_path(const char *path, uint32_t *parent_inode, char *name_out)
{
    char tmp[256];
    strncpy(tmp, path, sizeof(tmp));
    tmp[sizeof(tmp)-1] = '\0';

    char *last = strrchr(tmp, '/');
    if (!last)
        return -1;

    strcpy(name_out, last + 1);

    if (last == tmp) {
        *parent_inode = ROOT_INODE;
        return 0;
    }

    *last = '\0';
    return fs_lookup_path(tmp, parent_inode);
}
