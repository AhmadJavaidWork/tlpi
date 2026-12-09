#include "../lib/tlpi_hdr.h"

int main() {
    long pageSize = sysconf(_SC_PAGE_SIZE);
    printf("page size: %ld\n", pageSize);
    exit(EXIT_SUCCESS);
}
