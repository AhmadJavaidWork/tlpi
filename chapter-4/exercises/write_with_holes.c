#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int fd = open("holes.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        errExit("open");
    }

    char buf[] = "hello";
    ssize_t numWritten = write(fd, buf, sizeof(buf));
    if (numWritten == -1) {
        errExit("write");
    }

    if (lseek(fd, 1048576, SEEK_CUR) == -1) {
        errExit("lseek");
    }

    char new_buf[] = "world";
    numWritten = write(fd, new_buf, 5);
    if (numWritten == -1) {
        errExit("write");
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
