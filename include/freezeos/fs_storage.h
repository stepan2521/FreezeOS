
#ifndef FREEZEOS_FS_STORAGE_H
#define FREEZEOS_FS_STORAGE_H

#include <stdint.h>

typedef struct {
    void *context;

    uint32_t block_size;
    uint64_t block_count;

    int (*read_blocks)(
        void *context,
        uint64_t first_block,
        uint32_t block_count,
        void *buffer
    );

    int (*write_blocks)(
        void *context,
        uint64_t first_block,
        uint32_t block_count,
        const void *buffer
    );

    int (*flush)(void *context);

} fs_storage_t;

#endif
