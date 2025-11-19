#ifndef __UNZIP_CPIO_H__
#define __UNZIP_CPIO_H__

#include <stdint.h>

#define CPIO_MAGIC_SIZE 6

/**
 * Offset | Taille | Champ          | Description
 * -------+--------+----------------+------------------------------------------------------
 * 0x00   | 6      | c_magic        | "070701"  (format newc)
 * 0x06   | 8      | c_ino          | inode number (arbitraire)
 * 0x0E   | 8      | c_mode         | type + permissions (comme st_mode)
 * 0x16   | 8      | c_uid          | UID du propriétaire
 * 0x1E   | 8      | c_gid          | GID du propriétaire
 * 0x26   | 8      | c_nlink        | nombre de hardlinks
 * 0x2E   | 8      | c_mtime        | timestamp UNIX
 * 0x36   | 8      | c_filesize     | taille en bytes (0 si répertoire / symlink)
 * 0x3E   | 8      | c_devmajor     | major device
 * 0x46   | 8      | c_devminor     | minor device
 * 0x4E   | 8      | c_rdevmajor    | major device (pour fichier spécial cible)
 * 0x56   | 8      | c_rdevminor    | minor device
 * 0x5E   | 8      | c_namesize     | taille du nom + le \0 final
 * 0x66   | 8      | c_check        | ignoré (toujours "00000000")
*/
struct cpio_header {
    uint8_t magic[CPIO_MAGIC_SIZE];
    uint8_t ino[8];
    uint8_t mode[8];
    uint8_t uid[8];
    uint8_t gid[8];
    uint8_t nlink[8];
    uint8_t mtime[8];
    uint8_t filesize[8];
    uint8_t devmajor[8];
    uint8_t devminor[8];
    uint8_t rdevmajor[8];
    uint8_t rdevminor[8];
    uint8_t namesize[8];
    uint8_t check[8];
} __attribute__((packed));

#endif
