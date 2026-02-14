CC=gcc
CFLAGS=-Wall -Wextra -O2

CORE=core/fs_block.c core/fs_super.c core/fs_bitmap.c core/fs_inode.c core/fs_alloc.c core/fs_file.c core/fs_dir.c core/fs_path.c core/fs_ops.c

CORE_HDR=core/fs_types.h core/fs_block.h core/fs_super.h core/fs_bitmap.h core/fs_inode.h core/fs_alloc.h core/fs_file.h core/fs_dir.h core/fs_path.h core/fs_ops.h

all: mkfs.deadbeef

mkfs.deadbeef: mkfs/mkfs_deadbeef.c $(CORE) $(CORE_HDR)
	$(CC) $(CFLAGS) -o mkfs.deadbeef mkfs/mkfs_deadbeef.c $(CORE)

clean:
	rm -f mkfs.deadbeef
