#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file [-a]\n", argv[0]);
    }

    int opt = getopt(argc, argv, "a::");
    int openFlags = O_RDWR | O_CREAT;
    if (opt == 'a') {
        openFlags |= O_APPEND;
    } else {
        openFlags |= O_TRUNC;
    }

    int fd = open(argv[1], openFlags, 0644);

    ssize_t numRead;
    char buf[1024];
    while ((numRead = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
        if ((write(fd, buf, numRead)) == -1) {
            errExit("write");
        }
        if ((write(STDOUT_FILENO, buf, numRead)) == -1) {
            errExit("write");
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
