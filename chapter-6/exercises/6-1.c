#include <stdio.h>
#include <stdlib.h>

char globBuf[65536];
int primes[] = {2, 3, 5, 7};

static int square(int x) {
    int result;

    result = x * x;
    return result;
}

static void doCalc(int val) {
    printf("The square of %d is %d\n", val, square(val));
    if (val < 1000) {
        int t;

        t = val * val * val;
        printf("The cube of %d is %d\n", val, t);
    }
}

int main(int argc, char *argv[]) {
    static int key = 9973;
    static char mbuf[10240000];
    char *p;

    p = malloc(1024);
    doCalc(key);
    exit(EXIT_SUCCESS);
}

/* The mbuf is uninitialized static variable so it is stored in bss segment. The
 * executable stores only the location and the size of the bss segment, the
 * memory is allocated and zero-filled by the kernel when the program is laoded,
 * so the file stays small even though the process uses more than 10MB. */
