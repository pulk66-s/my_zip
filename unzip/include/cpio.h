#ifndef __UNZIP_CPIO_H__
#define __UNZIP_CPIO_H__

#include <stdint.h>

#define CPIO_MAGIC_SIZE 6

struct cpio_header {
    uint8_t magic[CPIO_MAGIC_SIZE];
};

#endif