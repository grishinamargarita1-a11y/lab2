#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool read_one(int32_t *a) {
    return scanf("%d", a) == 1;
}

static bool read_two(int32_t *a, int32_t *b) {
    return scanf("%d %d", a, b) == 2;
}

static void print_optional(bool found, int32_t value) {
    if (found)
        printf("%d\n", value);
    else
        puts("none");
}

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        int32_t x, y, result;
        bool ok = true;

        if (strcmp(cmd, "INSERT") == 0) {
            ok = read_one(&x);
            if (ok)
                avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            ok = read_one(&x);
            if (ok)
                avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            ok = read_one(&x);
            if (ok)
                puts(avlset_exists(set, x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            ok = read_one(&x);
            if (ok) {
                bool found = avlset_next(set, x, &result);
                print_optional(found, result);
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            ok = read_one(&x);
            if (ok) {
                bool found = avlset_prev(set, x, &result);
                print_optional(found, result);
            }
        } else if (strcmp(cmd, "KTH") == 0) {
            ok = read_one(&x);
            if (ok) {
                bool found = avlset_kth(set, (uint32_t)x, &result);
                print_optional(found, result);
            }
        } else if (strcmp(cmd, "RANK") == 0) {
            ok = read_one(&x);
            if (ok)
                printf("%u\n", avlset_rank(set, x));
        } else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            ok = read_two(&x, &y);
            if (ok)
                printf("%u\n", avlset_range_count(set, x, y));
        } else if (strcmp(cmd, "RANGE_SUM") == 0) {
            ok = read_two(&x, &y);
            if (ok)
                printf("%lld\n", (long long)avlset_range_sum(set, x, y));
        } else if (strcmp(cmd, "DELETE_RANGE") == 0) {
            ok = read_two(&x, &y);
            if (ok)
                avlset_delete_range(set, x, y);
        } else {
            fprintf(stderr, "unknown command: %s\n", cmd);
            ok = false;
        }

        if (!ok) {
            status = EXIT_FAILURE;
            break;
        }
    }
    avlset_destroy(set);
    return status;
}
