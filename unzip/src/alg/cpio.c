#include "cpio.h"
#include "unzip.h"
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

static uint8_t *read_file(const char *path)
{
    FILE *file = fopen(path, "rb");
    uint8_t *buffer;
    long length;

    if (!file)
        return NULL;
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);
    buffer = malloc(length + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);
    return buffer;
}

static int check_header(struct cpio_header *header)
{
    const uint8_t expected_magic[CPIO_MAGIC_SIZE] = {'0', '7', '0', '7', '0', '1'};

    for (int i = 0; i < CPIO_MAGIC_SIZE; i++) {
        if (header->magic[i] != expected_magic[i]) {
            errno = EINVAL;
            return 0;
        }
    }
    return 1;
}

static void print_header(struct cpio_header *header)
{
    printf("CPIO Header: (%ld)\n", sizeof(struct cpio_header));
    printf("  Magic: %.6s\n", header->magic);
    printf("  Inode: %.8s\n", header->ino);
    printf("  Mode: %.8s\n", header->mode);
    printf("  UID: %.8s\n", header->uid);
    printf("  GID: %.8s\n", header->gid);
    printf("  NLink: %.8s\n", header->nlink);
    printf("  MTime: %.8s\n", header->mtime);
    printf("  FileSize: %.8s\n", header->filesize);
    printf("  DevMajor: %.8s\n", header->devmajor);
    printf("  DevMinor: %.8s\n", header->devminor);
    printf("  RDevMajor: %.8s\n", header->rdevmajor);
    printf("  RDevMinor: %.8s\n", header->rdevminor);
    printf("  NameSize: %.8s\n", header->namesize);
    printf("  Check: %.8s\n", header->check);
}

static struct fs *parse_cpio(uint8_t *buffer)
{
    struct cpio_header *header = (struct cpio_header *)buffer;

    if (!check_header(header))
        return NULL;
    print_header(header);
    return NULL;
}

struct fs *unzip_cpio(struct args *args)
{
    uint8_t *buffer = read_file(args->path);
    struct fs *filesystem = NULL;

    if (!buffer)
        return NULL;
    filesystem = parse_cpio(buffer);
    if (!filesystem) {
        free(buffer);
        return NULL;
    }
    free(buffer);
    return filesystem;
}
