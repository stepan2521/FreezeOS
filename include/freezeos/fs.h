#ifndef FREEZEOS_FS_H
#define FREEZEOS_FS_H

#include <freezeos/fs_storage.h>
#include <freezeos/fs_format.h>

#define FS_MAX_NODES 64
#define FS_MAX_NAME_LENGTH 32
#define FS_MAX_FILE_SIZE 4096

typedef enum {
    FS_NODE_FILE,
    FS_NODE_DIRECTORY
} fs_node_type_t;

typedef struct {
    char name[FS_MAX_NAME_LENGTH];
    fs_node_type_t type;

    int parent;
    unsigned int size;

    char data[FS_MAX_FILE_SIZE];
    int used;
} fs_node_t;

void fs_initialize(void);
int fs_mount(fs_storage_t *storage);
int fs_format(void);
int fs_read_superblock(ffs_superblock_t *superblock);
int fs_validate_superblock(const ffs_superblock_t *superblock);
int fs_unmount(void);
int fs_create_superblock(ffs_superblock_t *superblock);
int fs_read_block(uint64_t block_number, void *buffer);
int fs_write_block(uint64_t block_number, const void *buffer);
int fs_write_superblock(const ffs_superblock_t *superblock);
int fs_write_empty_node_table(void);
int fs_write_root_node(void);
int fs_initialize_bitmap(unsigned char *bitmap,uint32_t data_block_count);
int fs_bitmap_set(unsigned char *bitmap, uint32_t block_number);
int fs_bitmap_is_used(const unsigned char *bitmap, uint32_t block_number);
int fs_bitmap_clear(unsigned char *bitmap, uint32_t block_number);
int fs_bitmap_find_free(const unsigned char *bitmap, uint32_t data_block_count);
int fs_bitmap_allocate(unsigned char *bitmap, uint32_t data_block_count);
int fs_write_bitmap(const unsigned char *bitmap);
int fs_read_bitmap(unsigned char *bitmap);
int fs_format_bitmap(void);
int fs_validate_bitmap(const unsigned char *bitmap, uint32_t data_block_count);
int fs_read_node_table(void);

#endif