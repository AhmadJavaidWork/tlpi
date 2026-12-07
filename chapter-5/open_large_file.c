#include "../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd;

    if (argc != 2 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file\n", argv[0]);
    }

    if ((fd = open(argv[1], O_RDONLY)) == -1) {
        errExit("open");
    }

    printf("large file opened successfully\n");

    if (close(fd) == -1) {
        errExit("close");
    }
}
