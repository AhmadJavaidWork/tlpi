#include "../lib/tlpi_hdr.h"
#include "fcntl.h"

int main(int argc, char *argv[]) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file\n", argv[0]);
    }

    int fd = open(argv[1], O_RDWR | O_SYNC);
    if (fd == -1) {
        errExit("open");
    }

    int flags = fcntl(fd, F_GETFL);
    if (flags == -1) {
        errExit("fcntl");
    }

    if (flags & O_SYNC) {
        printf("writes are synchronized\n");
    }

    if (flags & O_APPEND) {
        printf("writes are appended\n");
    } else {
        printf("writes are not appended\n");
    }

    int accessMode = flags & O_ACCMODE;
    if (accessMode == O_WRONLY || accessMode == O_RDWR) {
        printf("writes are permitted\n");
    }

    if (accessMode == O_RDONLY || accessMode == O_RDWR) {
        printf("reads are permitted\n");
    }

    flags |= O_APPEND;

    if (fcntl(fd, F_SETFL, flags) == -1) {
        errExit("fcntl");
    }

    printf("writes are appended now\n");

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
