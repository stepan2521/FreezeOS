
#include <freezeos/fs_ram.h>

#define FS_RAM_BLOCK_SIZE 512
#define FS_RAM_BLOCK_COUNT 128

static unsigned char ram_storage[FS_RAM_BLOCK_SIZE * FS_RAM_BLOCK_COUNT];

static int fs_ram_read(void *context, uint64_t first_block, uint32_t block_count, void *buffer) {
    unsigned char *source = (unsigned char *) context;

    if (source == 0 || buffer == 0) {
        return -1;
    }

    if (first_block >= FS_RAM_BLOCK_COUNT) {
        return -1;
    }

    if (block_count > FS_RAM_BLOCK_COUNT - first_block) {
        return -1;
    }

    unsigned int offset = first_block * FS_RAM_BLOCK_SIZE;
    unsigned int size = block_count * FS_RAM_BLOCK_SIZE;

    for (unsigned int i = 0; i < size; i++) {
        ((unsigned char *) buffer)[i] = source[offset + i];
    }

    return 0;
}

static int
fs_ram_write(void *context, uint64_t first_block, uint32_t block_count, const void *buffer) {
    unsigned char *destination = (unsigned char *) context;

    if (destination == 0 || buffer == 0) {
        return -1;
    }

    if (first_block >= FS_RAM_BLOCK_COUNT) {
        return -1;
    }

    if (block_count > FS_RAM_BLOCK_COUNT - first_block) {
        return -1;
    }

    unsigned int offset = first_block * FS_RAM_BLOCK_SIZE;
    unsigned int size = block_count * FS_RAM_BLOCK_SIZE;

    for (unsigned int i = 0; i < size; i++) {
        destination[offset + i] = ((const unsigned char *) buffer)[i];
    }

    return 0;
}

static int fs_ram_flush(void *context) {
    if (context == 0) {
        return -1;
    }

    return 0;
}

int fs_ram_initialize(fs_storage_t *storage) {
    if (storage == 0) {
        return -1;
    }

    for (unsigned int i = 0; i < sizeof(ram_storage); i++) {
        ram_storage[i] = 0;
    }

    storage->context = ram_storage;
    storage->block_size = FS_RAM_BLOCK_SIZE;
    storage->block_count = FS_RAM_BLOCK_COUNT;
    storage->read_blocks = fs_ram_read;
    storage->write_blocks = fs_ram_write;
    storage->flush = fs_ram_flush;

    return 0;
}
