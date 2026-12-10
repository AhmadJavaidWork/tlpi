#include "../../lib/tlpi_hdr.h"
#include <stdlib.h>

extern char **environ;

size_t environ_len() {
    size_t len = 0;
    while (environ[len] != NULL)
        len++;
    return len;
}

int invalid_name(const char *name) {
    if (name == NULL || strlen(name) == 0) {
        errno = EINVAL;
        return -1;
    }

    size_t len = strlen(name);

    for (int i = 0; i < len; i++) {
        if (name[i] == '=') {
            errno = EINVAL;
            return -1;
        }
    }

    return 0;
}

int unset_env(const char *name) {
    if (invalid_name(name)) {
        return -1;
    }

    if (getenv(name) == NULL) {
        return 0;
    }

    size_t len = strlen(name);

    for (char **ep = environ; *ep != NULL;) {
        if (strncmp(*ep, name, len) == 0 && (*ep)[len] == '=') {
            for (char **sp = ep; *sp != NULL; sp++) {
                sp[0] = sp[1];
            }
        } else {
            ep++;
        }
    }

    return 0;
}

int set_env(const char *name, const char *value, int overwrite) {
    if (invalid_name(name)) {
        return -1;
    }

    const char *old = getenv(name);
    if (old != NULL) {
        if (overwrite == 0) {
            return 0;
        }
        unset_env(name);
    }

    size_t name_len = strlen(name);
    size_t value_len = strlen(value);

    char *mem = malloc(name_len + 1 + value_len + 1);
    if (mem == NULL) {
        errno = ENOMEM;
        return -1;
    }

    if (sprintf(mem, "%s=%s", name, value) < 0) {
        free(mem);
        return -1;
    }

    if (putenv(mem) != 0) {
        return -1;
    }

    return 0;
}

void print_env() {
    for (char **ep = environ; *ep != NULL; ep++) {
        printf("%s\n", *ep);
    }
}

int main(int argc, char **argv) {
    printf("environ len: %zu\n", environ_len());
    printf("env: %s\n", getenv("env"));

    if (set_env("env", "dev", 0) != 0) {
        errExit("set_env");
    }
    printf("env: %s\n", getenv("env"));
    printf("environ len: %zu\n", environ_len());

    if (set_env("env", "prod", 0) != 0) {
        errExit("set_env");
    }
    printf("env: %s\n", getenv("env"));
    printf("environ len: %zu\n", environ_len());

    if (set_env("env", "prod", 1) != 0) {
        errExit("set_env");
    };
    printf("env: %s\n", getenv("env"));
    printf("environ len: %zu\n", environ_len());

    if (unset_env("env") != 0) {
        errExit("unset_env");
    }
    printf("environ len: %zu\n", environ_len());

    exit(EXIT_SUCCESS);
}
