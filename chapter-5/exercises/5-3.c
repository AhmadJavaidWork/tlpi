#include "../../lib/get_num.h"
#include "../../lib/tlpi_hdr.h"
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd, openFlags = O_RDWR | O_CREAT;
    long numBytes, i;

    if (argc < 3 || strcmp(argv[1], "--help") == 0) {
        usageErr("%s file num-bytes [x]\n", argv[0]);
    }

    if (argc == 3) {
        openFlags |= O_APPEND;
    }

    fd = open(argv[1], openFlags, 0644);
    if (fd == -1) {
        errExit("open");
    }

    numBytes = getLong(argv[2], GN_ANY_BASE, argv[2]);
    if (argc == 3) {
        for (i = 0; i < numBytes; i++) {
            if (write(fd, "a", 1) == -1) {
                errExit("write");
            }
        }
    } else {
        for (i = 0; i < numBytes; i++) {
            if (lseek(fd, 0, SEEK_END) == -1) {
                errExit("lseek");
            }
            if (write(fd, "a", 1) == -1) {
                errExit("write");
            }
        }
    }

    if (close(fd) == -1) {
        errExit("close");
    }

    exit(EXIT_SUCCESS);
}

/* Two processes have two different file descriptions but both point to the same
 * inode.
 * When the O_APPEND flag is given the kernel always goes to the end of the file
 * in the write system call (a system call is always atomic). This ensures that
 * even if another process wrote to the same file current process always goes to
 * end of the file before writing.
 * When the O_APPEND flag is not given the kernel writes to the file wherever
 * the current offset is at.
 * When Two processes running at the same time writing to the same file. The
 * lseek and write system calls are not done atomically so when the lseek call
 * happens on first process the second process can be scheduled and the second
 * process writes to the end of the file and when the first process is scheduled
 * the first process also writes to the same offset and hence the two processes
 * can write on each other's data. */
