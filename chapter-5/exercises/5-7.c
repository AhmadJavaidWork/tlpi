#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>
#include <string.h>
#include <sys/uio.h>

ssize_t write_v(int fd, const struct iovec *iov, int iovcnt) {
    size_t size = 0;
    for (int i = 0; i < iovcnt; i++) {
        size += iov[i].iov_len;
    }

    char *buf = malloc(size);
    if (buf == NULL) {
        return -1;
    }

    size_t off = 0;
    for (int i = 0; i < iovcnt; i++) {
        memcpy(buf + off, iov[i].iov_base, iov[i].iov_len);
        off += iov[i].iov_len;
    }

    ssize_t numWritten = write(fd, buf, size);
    free(buf);
    return numWritten;
}

ssize_t read_v(int fd, const struct iovec *iov, int iovcnt) {
    size_t size = 0;
    for (int i = 0; i < iovcnt; i++) {
        size += iov[i].iov_len;
    }

    char *buf = malloc(size);
    if (buf == NULL) {
        return -1;
    }

    ssize_t numRead = read(fd, buf, size);
    if (numRead == -1) {
        free(buf);
        return -1;
    }

    size_t off = 0;
    for (int i = 0; i < iovcnt && off < (size_t)numRead; i++) {
        size_t n = iov[i].iov_len;
        if (n > (size_t)numRead - off) {
            n = numRead - off;
        }
        memcpy(iov[i].iov_base, buf + off, n);
        off += n;
    }

    free(buf);
    return numRead;
}

int main() {
    int fd;
    struct iovec w_iov[3], r_iov[3];

    fd = open("test.txt", O_RDWR | O_TRUNC | O_CREAT, 0644);
    if (fd == -1) {
        errExit("open");
    }

    w_iov[0].iov_base = "Hello ";
    w_iov[0].iov_len = 6;

    r_iov[0].iov_base = malloc(w_iov[0].iov_len + 1);
    if (r_iov[0].iov_base == NULL) {
        errExit("malloc");
    }
    r_iov[0].iov_len = w_iov[0].iov_len;

    w_iov[1].iov_base = "world";
    w_iov[1].iov_len = 5;

    r_iov[1].iov_base = malloc(w_iov[1].iov_len + 1);
    if (r_iov[1].iov_base == NULL) {
        errExit("malloc");
    }
    r_iov[1].iov_len = w_iov[1].iov_len;

    w_iov[2].iov_base = "!!!";
    w_iov[2].iov_len = 3;

    r_iov[2].iov_base = malloc(w_iov[2].iov_len + 1);
    if (r_iov[2].iov_base == NULL) {
        errExit("malloc");
    }
    r_iov[2].iov_len = w_iov[2].iov_len;

    ssize_t numWritten = write_v(fd, w_iov, 3);
    if (numWritten == -1) {
        errExitEN(errno, "write_v\n");
    }

    if (lseek(fd, 0, SEEK_SET) == -1) {
        errExit("lseek");
    }

    ssize_t numRead = read_v(fd, r_iov, 3);
    if (numRead == -1) {
        errExitEN(errno, "read_v\n");
    }

    size_t left = numRead;
    for (int i = 0; i < 3; i++) {
        size_t n = (r_iov[i].iov_len) <= left ? r_iov[i].iov_len : left;
        ((char *)r_iov[i].iov_base)[n] = '\0';
        printf("%s", (char *)r_iov[i].iov_base);
        left -= n;
    }

    printf("\n");
    printf("numRead: %zd\n", numRead);
    printf("numWritten: %zd\n", numWritten);

    if (numWritten != numRead) {
        fatal("numWritten != numRead");
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    for (int i = 0; i < 3; i++) {
        free(r_iov[i].iov_base);
    }

    exit(EXIT_SUCCESS);
}
