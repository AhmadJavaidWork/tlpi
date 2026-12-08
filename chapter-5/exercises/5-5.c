#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd1, fd2;
    char buf[8];
    off_t offset1, offset2;

    fd1 = open("test.txt", O_RDWR | O_CREAT | O_ASYNC | O_APPEND, 0644);
    if (fd1 == -1) {
        errExit("open");
    }

    fd2 = dup(fd1);
    if (fd2 == -1) {
        errExit("dup");
    }

    int fd1_flags = fcntl(fd1, F_GETFL);
    if (fd1_flags == -1) {
        errExit("fcntl");
    }

    int fd2_flags = fcntl(fd2, F_GETFL);
    if (fd2_flags == -1) {
        errExit("fcntl");
    }

    if (fd1_flags != fd2_flags) {
        err_exit("flags don't match\n");
    }

    if ((fd1_flags & O_ASYNC && fd1_flags & O_APPEND) &&
        (fd2_flags & O_ASYNC && fd2_flags & O_APPEND)) {
        printf("flags match\n");
    } else {
        err_exit("flags don't match\n");
    }

    if (read(fd1, buf, 8) == -1) {
        errExit("read");
    }

    offset1 = lseek(fd1, 0, SEEK_CUR);
    if (offset1 == -1) {
        errExit("lseek");
    }

    offset2 = lseek(fd2, 0, SEEK_CUR);
    if (offset1 == -1) {
        errExit("lseek");
    }

    if (offset1 == offset2) {
        printf("offsets matched\n");
    }

    exit(EXIT_SUCCESS);
}
