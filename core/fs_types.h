#ifndef FS_TYPES_H
#define FS_TYPES_H

#include <stdint.h>

#define FS_BLOCK_SIZE      4096
#define FS_MAGIC           0xDEADBEEF

#define FS_TOTAL_BLOCKS    10240      // 40MB / 4KB
#define FS_BITMAP_BLOCKS   1

#define FS_INODE_COUNT     4096
#define FS_DIRECT_PTRS     12

#pragma pack(push, 1)

typedef struct {
    uint32_t magic;

    uint32_t total_blocks;
    uint32_t free_blocks;

    uint32_t bitmap_start;
    uint32_t bitmap_blocks;

    uint32_t inode_start;
    uint32_t inode_blocks;

    uint32_t data_start;
} fs_superblock_t;

typedef struct {
    uint16_t mode;
    uint16_t uid;
    uint16_t gid;

    uint32_t size;

    uint32_t direct[FS_DIRECT_PTRS];
    uint32_t indirect;

    uint32_t links;
} fs_inode_t;

typedef struct {
    uint32_t inode_no;
    char name[28];
} fs_dirent_t;

#pragma pack(pop)

#endif
