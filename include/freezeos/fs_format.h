
#ifndef FREEZEOS_FS_FORMAT_H
#define FREEZEOS_FS_FORMAT_H

#include <stdint.h>

#define FFS_MAGIC "FFS1"
#define FFS_VERSION 1
#define FFS_BLOCK_SIZE 512
#define FFS_SUPERBLOCK_BLOCK 0
#define FFS_NODE_TABLE_START 1
#define FFS_NODE_TABLE_BLOCKS 16
#define FFS_BITMAP_START 17
#define FFS_BITMAP_BLOCKS 1
#define FFS_DATA_BLOCKS_START 18
#define FFS_BITS_PER_BYTE 8
#define FFS_BITMAP_BITS (FFS_BITMAP_BLOCKS * FFS_BLOCK_SIZE * FFS_BITS_PER_BYTE)
#define FFS_MAX_DATA_BLOCKS FFS_BITMAP_BITS
#define FFS_MAX_NODES 128
#define FFS_BLOCK_FREE 0
#define FFS_BLOCK_USED 1

typedef struct {
    char magic[4];

    uint32_t version;
    uint32_t block_size;

    uint64_t total_blocks;

    uint64_t node_table_start;
    uint32_t node_table_blocks;

    uint64_t bitmap_start;
    uint32_t bitmap_blocks;

    uint64_t data_blocks_start;
    uint64_t root_node;

    unsigned char reserved[452];
} ffs_superblock_t;

_Static_assert(sizeof(ffs_superblock_t) == FFS_BLOCK_SIZE,
               "FFS superblock must be exactly 512 bytes");

#define FFS_NODE_TYPE_FILE 1
#define FFS_NODE_TYPE_DIRECTORY 2

typedef struct {
    uint8_t type;
    uint8_t flags;

    uint16_t reserved;

    uint32_t parent;

    char name[32];

    uint64_t size;
    uint64_t first_block;

    uint32_t block_count;
    uint32_t reserved2;
} ffs_node_t;

_Static_assert(sizeof(ffs_node_t) == 64, "FFS node must be exactly 64 bytes");

_Static_assert(
    FFS_NODE_TABLE_BLOCKS * FFS_BLOCK_SIZE /
    sizeof(ffs_node_t) == FFS_MAX_NODES,
    "FFS node table size mismatch"
);

#endif
