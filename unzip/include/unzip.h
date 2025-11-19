#ifndef __UNZIP_H__
#define __UNZIP_H__

struct args {
    char *path;
    char *alg;
};

struct file {
    char *name;
    int dir;
    struct file *next;
    union file_content {
        struct file **files;
        char *data;
    } content;
};

struct fs {
    struct file **files;
};

struct fs *unzip_cpio(struct args *args);

#endif
