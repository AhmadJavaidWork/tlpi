#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

static jmp_buf env;

void func1() {
    if (setjmp(env) == 0) {
        printf("Initial setjmp()\n");
    }
    printf("Returning from the setjmp() calling function\n");
}

int fib(int n) {
    if (n == 1)
        return 0;
    if (n == 2)
        return 1;
    return fib(n - 1) + fib(n - 2);
}

void func2() {
    printf("About to do longjmp()\n");
    longjmp(env, 1);
}

int main() {
    func1();
    int fibOf10 = fib(100);
    printf("fib of 10: %d\n", fibOf10);
    func2();
    exit(EXIT_SUCCESS);
}

/* The longjmp() tries to unwind the stack back to a frame that called setjmp()
 * but the stack frame doesn't exist so undefined behavior can happen because of
 * that. */
