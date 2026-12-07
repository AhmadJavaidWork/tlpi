#include "../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd;
    long size, i = 0;
    off_t offset;
#define BUF_SIZE 1024
    char buf[BUF_SIZE];

    if (argc != 3 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s filename size\n", argv[0]);
    }

    fd = open(argv[1], O_RDWR | O_TRUNC | O_CREAT, 0644);
    if (fd == -1) {
        errExit("open");
    }

    size = getLong(argv[2], GN_ANY_BASE, "size");
    for (int j = 0; j < BUF_SIZE; j++) {
        buf[j] = 'a';
    }

    while (i < size) {
        if ((write(fd, buf, BUF_SIZE)) == -1) {
            errExit("write");
        }
        i += BUF_SIZE;
    }

    offset = lseek(fd, 0, SEEK_CUR);
    if ((write(fd, buf, i - size)) == -1) {
        errExit("write");
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
