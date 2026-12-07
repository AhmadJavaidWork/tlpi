#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int inputFd, outputFd;
    ssize_t numRead, holeSize = 0;
    char buf[1024];

    if (argc != 3 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s input-file output-file\n", argv[0]);
    }

    inputFd = open(argv[1], O_RDONLY);
    if (inputFd == -1) {
        errExit("open");
    }

    outputFd = open(argv[2], O_RDWR | O_CREAT, 0644);
    if (outputFd == -1) {
        errExit("open");
    }

    while ((numRead = read(inputFd, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < numRead; i++) {
            if (buf[i] == '\0') {
                holeSize++;
            } else if (holeSize > 0) {
                if (lseek(outputFd, holeSize, SEEK_CUR) == -1) {
                    errExit("lseek");
                }
                if (write(outputFd, &buf[i], 1) == -1) {
                    errExit("write");
                }
                holeSize = 0;
            } else {
                if (write(outputFd, &buf[i], 1) == -1) {
                    errExit("write");
                }
            }
        }
    }

    if (numRead == -1) {
        errExit("read");
    }

    if (holeSize > 0) {
        if (lseek(outputFd, holeSize - 1, SEEK_CUR) == -1) {
            errExit("lseek");
        }
        if (write(outputFd, "", 1) == -1) {
            errExit("write");
        }
    }

    if (close(inputFd) == -1) {
        errExit("close");
    }

    if (close(outputFd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
