#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>

int main() {
    int fd1, fd2, fd3;

    fd1 = open("test.txt", O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IRUSR);
    if (fd1 == -1) {
        errExit("open");
    }

    fd2 = dup(fd1);
    if (fd2 == -1) {
        errExit("dup");
    }

    fd3 = open("test.txt", O_RDWR);
    if (fd3 == -1) {
        errExit("open");
    }

    if (write(fd1, "Hello,", 6) == -1) {
        errExit("write");
    }

    if (write(fd2, "world", 6) == -1) {
        errExit("write");
    }

    if (lseek(fd2, 0, SEEK_SET) == -1) {
        errExit("lseek");
    }

    if (write(fd1, "HELLO,", 6) == -1) {
        errExit("write");
    }

    if (write(fd3, "Gidday", 6) == -1) {
        errExit("write");
    }

    if (close(fd1) == -1) {
        errExit("close");
    }

    if (close(fd2) == -1) {
        errExit("close");
    }

    if (close(fd3) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
