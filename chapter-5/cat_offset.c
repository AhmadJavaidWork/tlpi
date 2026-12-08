#include "../lib/get_num.h"
#include "../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd;
    off_t off;
    long len;

    if (argc != 4 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file offset length\n", argv[0]);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        errExit("open");
    }

    off = atoll(argv[2]);
    len = getLong(argv[3], GN_ANY_BASE, argv[3]);
    if (lseek(fd, off, SEEK_SET) == -1) {
        errExit("lseek");
    }

    char buf[len + 1];
    if (read(fd, buf, len + 1) == -1) {
        errExit("read");
    }
    buf[len] = '\0';

    printf("%s\n", buf);

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
