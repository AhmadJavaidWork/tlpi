#include "../../lib/tlpi_hdr.h"

typedef size_t header_t;

typedef struct node_t {
    header_t header;
    struct node_t *next;
    struct node_t *prev;
} node_t;

typedef struct block_t {
    header_t header;
    char data[];
} block_t;

typedef struct free_list_t {
    node_t *head;
} free_list_t;

static free_list_t freeList = {.head = NULL};

static size_t calBlockSize(size_t size) {
    size_t s = (size + sizeof(header_t) + 15) & ~(size_t)15;
    return s < sizeof(node_t) ? 32 : s;
}

static block_t *toBlock(void *p) {
    return (block_t *)((char *)p - sizeof(header_t));
}

static size_t getBlockSize(void *p) {
    block_t *blk = toBlock(p);
    return blk->header;
}

void *my_malloc(size_t size) {
    size_t blockSize = calBlockSize(size);

    if (freeList.head != NULL) {
        node_t *n = freeList.head;
        while (n != NULL && n->header < blockSize) {
            n = n->next;
        }

        if (n != NULL) {
            if (freeList.head == n) {
                freeList.head = n->next;
            } else {
                n->prev->next = n->next;
            }
            if (n->next != NULL) {
                n->next->prev = n->prev;
            }

            return ((block_t *)(n))->data;
        }
    }

    block_t *blk = sbrk(blockSize);
    if (blk == (void *)-1) {
        return NULL;
    }

    blk->header = blockSize;
    return blk->data;
}

static void appendToFreeList(void *p) {
    node_t *n = (node_t *)toBlock(p);
    n->next = freeList.head;
    if (freeList.head != NULL) {
        freeList.head->prev = n;
    }

    n->prev = NULL;
    freeList.head = n;
}

void my_free(void *p) {
    if (p == NULL) {
        return;
    }

    appendToFreeList(p);
};

static void printFreeList() {
    if (freeList.head == NULL) {
        return;
    }

    node_t *tmp = freeList.head;

    while (tmp != NULL) {
        printf("[size: %zu]", tmp->header);
        tmp = tmp->next;
        if (tmp != NULL) {
            printf(" -> ");
        }
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    int *a = my_malloc(sizeof(int));
    if (a == NULL) {
        errExit("my_malloc");
    }

    char *b = my_malloc(sizeof(char));
    if (b == NULL) {
        errExit("my_malloc");
    }

    char *c = my_malloc(sizeof(char));
    if (c == NULL) {
        errExit("my_malloc");
    }

    char *d = my_malloc(27);
    if (d == NULL) {
        errExit("my_malloc");
    }

    *a = 10;
    *b = 'b';
    *c = 'c';
    strcpy(d, "abcdefghijklmnopqrstuvwxyz");

    printf("block size of a: %zu\n", getBlockSize(a));
    printf("block size of b: %zu\n", getBlockSize(b));
    printf("block size of c: %zu\n", getBlockSize(c));
    printf("block size of d: %zu\n", getBlockSize(d));

    printf("a: %d\n", *a);
    printf("b: %c\n", *b);
    printf("c: %c\n", *c);
    printf("d: %s\n", d);

    my_free(a);
    printFreeList();

    a = my_malloc(sizeof(char));
    if (a == NULL) {
        errExit("my_malloc");
    }

    *a = 'a';

    printf("a: %c\n", *a);

    my_free(a);
    my_free(b);
    my_free(c);
    my_free(d);

    printFreeList();

    exit(EXIT_SUCCESS);
}
