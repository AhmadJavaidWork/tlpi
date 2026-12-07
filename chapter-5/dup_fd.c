#include "../lib/tlpi_hdr.h"
#include "fcntl.h"

int main(int argc, char *argv[]) {
    int firstFd, secondFd, thirdFd, fourthFd, firstBytesRead;
    char firstBuf[12];

    if (argc != 2 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file\n", argv[0]);
    }

    firstFd = open(argv[1], O_RDONLY, 0644);
    if (firstFd == -1) {
        errExit("open");
    }

    secondFd = dup(firstFd);
    if (secondFd == -1) {
        errExit("dup");
    }

    thirdFd = dup2(firstFd, 5);
    if (thirdFd == -1) {
        errExit("dup2");
    }

    fourthFd = fcntl(firstFd, F_DUPFD, 10);
    if (fourthFd == -1) {
        errExit("fcntl");
    }

    printf("firstFd: %d\n", firstFd);
    printf("secondFd: %d\n", secondFd);
    printf("thirdFd: %d\n", thirdFd);
    printf("fourthFd: %d\n", fourthFd);

    firstBytesRead = read(firstFd, firstBuf, sizeof(firstBuf));
    if (firstBytesRead == -1) {
        errExit("read");
    }

    off_t firstOffset = lseek(firstFd, 0, SEEK_CUR);
    if (firstOffset == -1) {
        errExit("lseek");
    }

    off_t secondOffset = lseek(secondFd, 0, SEEK_CUR);
    if (secondOffset == -1) {
        errExit("lseek");
    }

    off_t thirdOffset = lseek(thirdFd, 0, SEEK_CUR);
    if (thirdOffset == -1) {
        errExit("lseek");
    }

    off_t fourthOffset = lseek(fourthFd, 0, SEEK_CUR);
    if (fourthOffset == -1) {
        errExit("lseek");
    }

    if (firstOffset == secondOffset && firstOffset == thirdOffset &&
        firstOffset == fourthOffset) {
        printf("offset: %ld\n", firstOffset);
        printf("file description is shared\n");
    }

    if (close(firstFd) == -1) {
        errExit("close");
    }

    if (close(secondFd) == -1) {
        errExit("close");
    }

    if (close(thirdFd) == -1) {
        errExit("close");
    }

    if (close(fourthFd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}
