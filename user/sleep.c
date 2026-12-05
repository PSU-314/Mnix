#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(2, "usage: sleep <ticks>\n");
        exit(1);
    }

    char *s = argv[1];
    if (*s == '\0') {
        fprintf(2, "sleep: empty argument\n");
        exit(1);
    }

    for (; *s; s++) {
        if (*s < '0' || *s > '9') {
            fprintf(2, "sleep: invalid argument: %s\n", argv[1]);
            exit(1);
        }
    }

    int nticks = atoi(argv[1]);
    if (pause(nticks) < 0) {
        fprintf(2, "sleep: interrupted\n");
        exit(1);
    }

    exit(0);
}
