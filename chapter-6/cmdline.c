#include "../lib/tlpi_hdr.h"
#include <fcntl.h>

int main() {
    int fd = open("/proc/self/cmdline", O_RDONLY);
    if (fd == -1) {
        errExit("open");
    }

#define BUF_SIZE 10
    char buf[BUF_SIZE];
    ssize_t numRead;
    while ((numRead = read(fd, buf, 10)) > 0) {
        int j = 0;
        while (j < numRead) {
            while (j < numRead && buf[j] != '\0') {
                printf("%c", buf[j]);
                j += 1;
            }
            if (j < numRead && buf[j] == '\0') {
                j += 1;
                printf("\n");
            }
        }
    }

    if (numRead == -1) {
        errExit("read");
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
