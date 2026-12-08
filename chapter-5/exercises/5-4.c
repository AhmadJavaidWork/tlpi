#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>

int dup_1fn(int fd) {
    if (fcntl(fd, F_GETFL) == -1) {
        errno = EBADF;
        return -1;
    }

    return fcntl(fd, F_DUPFD, fd);
}

int dup_2fn(int oldFd, int newFd) {
    if (fcntl(oldFd, F_GETFL) == -1) {
        errno = EBADF;
        return -1;
    } else if (oldFd == newFd) {
        return newFd;
    }

    if (fcntl(newFd, F_GETFL) != -1) {
        close(newFd);
    }

    return fcntl(oldFd, F_DUPFD, newFd);
}

int main() {
    int fd, dup_1, dup_2;

    fd = open("test.txt", O_RDONLY | O_CREAT, 0644);
    if (fd == -1) {
        errExit("open");
    }
    printf("fd1: %d\n", fd);

    dup_1 = dup_1fn(fd);
    if (dup_1 == -1) {
        errExit("fcntl");
    }
    printf("dup_1: %d\n", dup_1);

    dup_2 = dup_2fn(fd, dup_1 + 1);
    if (dup_2 == -1) {
        errExitEN(errno, "dup2 failed\n");
    }
    printf("dup_2: %d\n", dup_2);

    if (close(fd) == -1) {
        errExit("close");
    }
    if (close(dup_1) == -1) {
        errExit("close");
    }
    if (close(dup_2) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
