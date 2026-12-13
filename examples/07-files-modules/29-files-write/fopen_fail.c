#include <stdio.h>

int main(void) {
    FILE* f = fopen("no_such_dir/scores.txt", "w");
    if (f == NULL) {
        perror("fopen");
    }

    FILE* g = fopen("/proc/version", "w");
    if (g == NULL) {
        perror("fopen");
    }

    return 0;
}
