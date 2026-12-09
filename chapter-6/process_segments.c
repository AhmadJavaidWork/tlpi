#include "../lib/tlpi_hdr.h"

int a = 10;
int arr[1024];
extern char etext, edata, end;

int main() {
    printf("end of text segment is: %p\n", &etext);
    printf("end of initialized data segment is: %p\n", &edata);
    printf("end of uninitialized data segment is: %p\n", &end);
    exit(EXIT_SUCCESS);
}
