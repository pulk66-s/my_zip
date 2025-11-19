#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include "unzip.h"
#include <string.h>

static struct args *parse_args(int ac, char **av)
{
    struct args *args = NULL;

    args = malloc(sizeof(struct args));
    if (!args)
        return NULL;
    memset(args, 0, sizeof(struct args));
    for (int i = 0; i < ac; i++) {
        if (strcmp(av[i], "--alg") == 0) {
            if (i + 1 >= ac) {
                free(args);
                errno = EINVAL;
                return NULL;
            }
            args->alg = av[i + 1];
            i++;
        } else {
            args->path = av[i];
        }
    }
    if (!args->path || !args->alg) {
        free(args);
        errno = EINVAL;
        return NULL;
    }
    return args;
}

static int launch_algorithm(struct args *args)
{
    struct fs *filesystem = NULL;

    if (!args) {
        errno = EINVAL;
        return -1;
    }
    if (strcmp(args->alg, "cpio") == 0) {
        filesystem = unzip_cpio(args);
        if (!filesystem)
            return -1;
    } else {
        errno = EINVAL;
        return -1;
    }
    return 0;
}

int main(int ac, char **av)
{
    struct args *args = parse_args(ac, av);

    if (!args) {
        perror("Error parsing arguments");
        return EXIT_FAILURE;
    }
    if (launch_algorithm(args) != 0) {
        perror("Error launching algorithm");
        free(args);
        return EXIT_FAILURE;
    }
    free(args);
    return EXIT_SUCCESS;
}
