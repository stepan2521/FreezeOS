#include <freezeos/fs.h>

static fs_node_t nodes[FS_MAX_NODES];
static int root_node = -1;
static fs_storage_t *storage = 0;
static unsigned char fs_bitmap[FFS_BLOCK_SIZE];
static int filesystem_mounted = 0;
static ffs_node_t fs_disk_nodes[FFS_MAX_NODES];

void fs_initialize(void) {
    for (unsigned int i = 0; i < FS_MAX_NODES; i++) {
        nodes[i].used = 0;
    }

    root_node = 0;

    nodes[root_node].used = 1;
    nodes[root_node].type = FS_NODE_DIRECTORY;
    nodes[root_node].parent = -1;
    nodes[root_node].size = 0;
    nodes[root_node].name[0] = '/';
    nodes[root_node].name[1] = '\0';
}

int fs_mount(fs_storage_t *new_storage) {
    if (storage != 0 || filesystem_mounted) return -1;

    if (new_storage == 0) return -1;
    if (new_storage->read_blocks == 0 || new_storage->write_blocks == 0 || new_storage->flush == 0 || new_storage->block_size == 0 || new_storage->block_count == 0) return -1;
    if (new_storage->block_size != FFS_BLOCK_SIZE) return -1;

    storage = new_storage;

    ffs_superblock_t superblock;
    if (fs_read_superblock(&superblock) != 0) {
        fs_unmount();
        return -1;
    }
    if (fs_validate_superblock(&superblock) != 0) {
        fs_unmount();
        return -1;
    }
    if (fs_read_bitmap(fs_bitmap) != 0) {
        fs_unmount();
        return -1;
    }
    uint32_t data_block_count = superblock.total_blocks - superblock.data_blocks_start;

    if (fs_validate_bitmap(fs_bitmap, data_block_count) != 0) {
        fs_unmount();
        return -1;
    }
    if (fs_read_node_table() != 0) {
        fs_unmount();
        return -1;
    }

    filesystem_mounted = 1;

    return 0;
}

int fs_read_superblock(ffs_superblock_t *superblock) {
    if (storage == 0 || superblock == 0) return -1;
    if (storage->block_size != FFS_BLOCK_SIZE) return -1;
    if (storage->block_count <= FFS_SUPERBLOCK_BLOCK) return -1;
    if (storage->read_blocks(storage->context, FFS_SUPERBLOCK_BLOCK, 1, superblock) != 0) return -1;
    return 0;
}

int fs_validate_superblock(const ffs_superblock_t *superblock) {
    if (storage == 0 || superblock == 0) return -1;
    if (superblock->magic[0] != 'F' || superblock->magic[1] != 'F' || superblock->magic[2] != 'S' || superblock->magic[3] != '1') return -1;
    if (superblock->version != FFS_VERSION) return -1;
    if (superblock->block_size != FFS_BLOCK_SIZE) return -1;
    if (superblock->total_blocks < FFS_DATA_BLOCKS_START) return -1;
    if (superblock->node_table_start != FFS_NODE_TABLE_START || superblock->node_table_blocks != FFS_NODE_TABLE_BLOCKS) return -1;
    if (superblock->bitmap_start != FFS_BITMAP_START || superblock->bitmap_blocks != FFS_BITMAP_BLOCKS) return -1;
    if (superblock->data_blocks_start != FFS_DATA_BLOCKS_START) return -1;
    if (superblock->root_node >= FFS_MAX_NODES) return -1;
    if (superblock->total_blocks > storage->block_count) return -1;
    if (superblock->total_blocks <= superblock->data_blocks_start) return -1;

    uint64_t data_block_count = superblock->total_blocks - superblock->data_blocks_start;
    uint64_t bitmap_capacity = (uint64_t) superblock->bitmap_blocks * FFS_BLOCK_SIZE * 8;
    if (data_block_count > bitmap_capacity) return -1;

    if (superblock->node_table_start > superblock->total_blocks || superblock->node_table_blocks > superblock->total_blocks - superblock->node_table_start) return -1;
    if (superblock->bitmap_start > superblock->total_blocks || superblock->bitmap_blocks > superblock->total_blocks - superblock->bitmap_start) return -1;

    uint64_t node_table_end = superblock->node_table_start + superblock->node_table_blocks;
    uint64_t bitmap_end = superblock->bitmap_start + superblock->bitmap_blocks;
    if (node_table_end > superblock->total_blocks || bitmap_end > superblock->total_blocks) return -1;
    if (node_table_end > superblock->bitmap_start) return -1;
    if (bitmap_end > superblock->data_blocks_start) return -1;

    return 0;
}

int fs_unmount(void) {
    if (storage == 0) return -1;

    if (filesystem_mounted) {
        if (fs_write_bitmap(fs_bitmap) != 0) return -1;
    }

    filesystem_mounted = 0;
    storage = 0;

    return 0;
}

int fs_create_superblock(ffs_superblock_t *superblock) {
    if (storage == 0 || superblock == 0) return -1;
    if (storage->block_size != FFS_BLOCK_SIZE) return -1;
    if (storage->block_count <= FFS_DATA_BLOCKS_START) return -1;

    superblock->magic[0] = 'F';
    superblock->magic[1] = 'F';
    superblock->magic[2] = 'S';
    superblock->magic[3] = '1';

    superblock->version = FFS_VERSION;
    superblock->block_size = FFS_BLOCK_SIZE;
    superblock->total_blocks = storage->block_count;

    superblock->node_table_start = FFS_NODE_TABLE_START;
    superblock->node_table_blocks = FFS_NODE_TABLE_BLOCKS;

    superblock->bitmap_start = FFS_BITMAP_START;
    superblock->bitmap_blocks = FFS_BITMAP_BLOCKS;

    superblock->data_blocks_start = FFS_DATA_BLOCKS_START;
    superblock->root_node = 0;

    for (unsigned int i = 0; i < sizeof(superblock->reserved); i++) {
        superblock->reserved[i] = 0;
    }

    return fs_validate_superblock(superblock);
}

int fs_read_block(uint64_t block_number, void *buffer) {
    if (storage == 0 || buffer == 0) return -1;
    if (block_number >= storage->block_count) return -1;
    if (storage->read_blocks(storage->context, block_number, 1, buffer) != 0) return -1;
    return 0;
}

int fs_write_block(uint64_t block_number, const void *buffer) {
    if (storage == 0 || buffer == 0) return -1;
    if (block_number >= storage->block_count) return -1;
    if (storage->write_blocks(storage->context, block_number, 1, buffer) != 0) return -1;
    return 0;
}

int fs_write_superblock(const ffs_superblock_t *superblock) {
    if (superblock == 0) return -1;
    if (fs_validate_superblock(superblock) != 0) return -1;
    if (fs_write_block(FFS_SUPERBLOCK_BLOCK, superblock) != 0) return -1;
    if (storage->flush(storage->context) != 0) return -1;
    return 0;
}

int fs_write_empty_node_table(void) {
    unsigned char block[FFS_BLOCK_SIZE];

    for (unsigned int i = 0; i < FFS_BLOCK_SIZE; i++) {
        block[i] = 0;
    }

    for (unsigned int i = 0; i < FFS_NODE_TABLE_BLOCKS; i++) {
        if (fs_write_block(FFS_NODE_TABLE_START + i, block) != 0) return -1;
    }

    return 0;
}

int fs_write_root_node(void) {
    ffs_node_t root;

    root.type = FFS_NODE_TYPE_DIRECTORY;
    root.flags = 0;
    root.reserved = 0;
    root.parent = 0;

    root.name[0] = '/';
    for (unsigned int i = 1; i < sizeof(root.name); i++) {
        root.name[i] = '\0';
    }

    root.size = 0;
    root.first_block = 0;
    root.block_count = 0;
    root.reserved2 = 0;

    unsigned char block[FFS_BLOCK_SIZE];
    if (fs_read_block(FFS_NODE_TABLE_START, block) != 0) return -1;

    ffs_node_t *nodes = (ffs_node_t *) block;
    nodes[0] = root;

    if (fs_write_block(FFS_NODE_TABLE_START, block) != 0) return -1;
    return 0;
}

int fs_initialize_bitmap(unsigned char *bitmap, uint32_t data_block_count) {
    if (bitmap == 0 || data_block_count > FFS_MAX_DATA_BLOCKS) return -1;

    for (uint32_t i = 0; i < FFS_BITMAP_BLOCKS * FFS_BLOCK_SIZE; i++) {
        bitmap[i] = FFS_BLOCK_FREE;
    }

    for (uint32_t i = data_block_count; i < FFS_MAX_DATA_BLOCKS; i++) {
        if (fs_bitmap_set(bitmap, i) != 0) return -1;
    }

    return 0;
}

int fs_bitmap_set(unsigned char *bitmap, uint32_t block_number) {
    if (bitmap == 0 || block_number >= FFS_MAX_DATA_BLOCKS) return -1;

    uint32_t byte_index = block_number / 8;
    uint32_t bit_index = block_number % 8;
    bitmap[byte_index] |= (1U << bit_index);

    return 0;
}

int fs_bitmap_is_used(const unsigned char *bitmap, uint32_t block_number) {
    if (bitmap == 0 || block_number >= FFS_MAX_DATA_BLOCKS) return -1;

    uint32_t byte_index = block_number / 8;
    uint32_t bit_index = block_number % 8;
    return (bitmap[byte_index] & (1U << bit_index)) != 0;
}

int fs_bitmap_clear(unsigned char *bitmap, uint32_t block_number) {
    if (bitmap == 0 || block_number >= FFS_MAX_DATA_BLOCKS) return -1;

    uint32_t byte_index = block_number / 8;
    uint32_t bit_index = block_number % 8;
    bitmap[byte_index] &= ~(1U << bit_index);

    return 0;
}

int fs_bitmap_find_free(const unsigned char *bitmap, uint32_t data_block_count) {
    if (bitmap == 0 || data_block_count > FFS_MAX_DATA_BLOCKS) return -1;

    for (uint32_t i = 0; i < data_block_count; i++) {
        if (fs_bitmap_is_used(bitmap, i) == FFS_BLOCK_FREE) return (int) i;
    }

    return -1;
}

int fs_bitmap_allocate(unsigned char *bitmap, uint32_t data_block_count) {
    int block_number = fs_bitmap_find_free(bitmap, data_block_count);
    if (block_number < 0) return -1;
    if (fs_bitmap_set(bitmap, (uint32_t) block_number) != 0) return -1;
    return block_number;
}

int fs_write_bitmap(const unsigned char *bitmap) {
    if (storage == 0 || bitmap == 0) return -1;
    if (fs_write_block(FFS_BITMAP_START, bitmap) != 0) return -1;
    if (storage->flush(storage->context) != 0) return -1;
    return 0;
}

int fs_read_bitmap(unsigned char *bitmap) {
    if (storage == 0 || bitmap == 0) return -1;
    if (fs_read_block(FFS_BITMAP_START, bitmap) != 0) return -1;
    return 0;
}

int fs_format_bitmap(void) {
    if (storage == 0) return -1;
    if (storage->block_count <= FFS_DATA_BLOCKS_START) return -1;

    uint32_t data_block_count = storage->block_count - FFS_DATA_BLOCKS_START;

    if (fs_initialize_bitmap(fs_bitmap, data_block_count) != 0) return -1;
    if (fs_write_bitmap(fs_bitmap) != 0) return -1;

    return 0;
}

int fs_format(void) {
    if (storage == 0) return -1;

    ffs_superblock_t superblock;
    if (fs_create_superblock(&superblock) != 0) return -1;
    if (fs_write_empty_node_table() != 0) return -1;
    if (fs_write_root_node() != 0) return -1;
    if (fs_format_bitmap() != 0) return -1;
    if (fs_write_superblock(&superblock) != 0) return -1;

    return 0;
}

int fs_validate_bitmap(const unsigned char *bitmap, uint32_t data_block_count) {
    if (bitmap == 0 || data_block_count > FFS_MAX_DATA_BLOCKS) return -1;

    for (uint32_t i = data_block_count; i < FFS_MAX_DATA_BLOCKS; i++) {
        if (fs_bitmap_is_used(bitmap, i) != FFS_BLOCK_USED) return -1;
    }

    return 0;
}

int fs_read_node_table(void) {
    if (storage == 0) {
        return -1;
    }

    if (storage->read_blocks(storage->context, FFS_NODE_TABLE_START, FFS_NODE_TABLE_BLOCKS, fs_disk_nodes) != 0) {
        return -1;
    }

    return 0;
}