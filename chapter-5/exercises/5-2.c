#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd;

    if (argc != 2 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file\n", argv[0]);
    }

    fd = open(argv[1], O_RDWR | O_APPEND);
    if (fd == -1) {
        errExit("open");
    }

    if (lseek(fd, 0, SEEK_SET) == -1) {
        errExit("lseek");
    }

    if (write(fd, "hello world", 11) == -1) {
        errExit("write");
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
