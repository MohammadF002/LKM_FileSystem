#include <string.h>
#include <stdlib.h>

#include "fs_types.h"
#include "fs_inode.h"
#include "fs_file.h"
#include "fs_dir.h"

int fs_dir_lookup(uint32_t dir_inode, const char *name, uint32_t *inode_out)
{
    fs_inode_t inode;
    if (fs_inode_read(dir_inode, &inode) != 0)
        return -1;

    uint32_t entries = inode.size / sizeof(fs_dirent_t);

    for (uint32_t i = 0; i < entries; i++) {
        fs_dirent_t entry;
        fs_read_file(dir_inode, &entry, sizeof(entry), i * sizeof(entry));

        if (strcmp(entry.name, name) == 0) {
            *inode_out = entry.inode_no;
            return 0;
        }
    }

    return -1;
}

int fs_dir_add(uint32_t dir_inode, const char *name, uint32_t inode_no)
{
    fs_inode_t inode;
    if (fs_inode_read(dir_inode, &inode) != 0)
        return -1;

    fs_dirent_t entry;
    entry.inode_no = inode_no;
    strncpy(entry.name, name, sizeof(entry.name));
    entry.name[sizeof(entry.name)-1] = '\0';

    return fs_write_file(dir_inode, &entry, sizeof(entry), inode.size);
}

int fs_dir_remove(uint32_t dir_inode, const char *name)
{
    fs_inode_t inode;
    if (fs_inode_read(dir_inode, &inode) != 0)
        return -1;

    uint32_t entries = inode.size / sizeof(fs_dirent_t);

    for (uint32_t i = 0; i < entries; i++) {
        fs_dirent_t entry;
        fs_read_file(dir_inode, &entry, sizeof(entry), i * sizeof(entry));

        if (strcmp(entry.name, name) == 0) {

            if (i != entries - 1) {
                fs_dirent_t last;
                fs_read_file(dir_inode, &last, sizeof(last),
                             (entries - 1) * sizeof(last));

                fs_write_file(dir_inode, &last, sizeof(last),
                              i * sizeof(last));
            }

            fs_shrink_file(dir_inode,
                           (entries - 1) * sizeof(fs_dirent_t));

            return 0;
        }
    }

    return -1;
}
