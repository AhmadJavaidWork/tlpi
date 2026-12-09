#include "../lib/tlpi_hdr.h"
#include <sys/wait.h>

int main() {
    int wstatus;
    pid_t pid = fork();
    if (pid == -1) {
        errExit("fork");
    }
    switch (pid) {
    case 0:
        printf("Child:\n");
        pid_t cpid = getpid();
        pid_t cppid = getppid();
        printf("\tChild process id: %d\n", cpid);
        printf("\tChild parent process id: %d\n", cppid);
        _exit(EXIT_SUCCESS);
    default:
        printf("Parent:\n");
        pid_t ppid = getpid();
        pid_t pppid = getppid();
        printf("\tParent process id: %d\n", ppid);
        printf("\tParent parent process id: %d\n", pppid);
        waitpid(pid, &wstatus, 0);
        exit(EXIT_SUCCESS);
    }
}
