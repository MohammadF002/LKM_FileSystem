#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fs_types.h"
#include "fs_block.h"

static FILE *disk = NULL;

int block_create(const char *path, uint32_t total_blocks)
{
    disk = fopen(path, "w+b");
    if (!disk)
        return -1;

    char zero[FS_BLOCK_SIZE];
    memset(zero, 0, FS_BLOCK_SIZE);

    for (uint32_t i = 0; i < total_blocks; i++)
        fwrite(zero, FS_BLOCK_SIZE, 1, disk);

    fflush(disk);
    return 0;
}

int block_open(const char *path)
{
    disk = fopen(path, "r+b");
    if (!disk)
        return -1;
    return 0;
}

int block_read(uint32_t block_no, void *buf)
{
    fseek(disk, block_no * FS_BLOCK_SIZE, SEEK_SET);
    return fread(buf, FS_BLOCK_SIZE, 1, disk);
}

int block_write(uint32_t block_no, const void *buf)
{
    fseek(disk, block_no * FS_BLOCK_SIZE, SEEK_SET);
    int r = fwrite(buf, FS_BLOCK_SIZE, 1, disk);
    fflush(disk);
    return r;
}

void block_close(void)
{
    if (disk)
        fclose(disk);
    disk = NULL;
}
