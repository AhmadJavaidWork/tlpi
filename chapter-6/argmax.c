#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    long argmax = sysconf(_SC_ARG_MAX);
    printf("Max args: %ld\n", argmax);
    exit(EXIT_SUCCESS);
}
