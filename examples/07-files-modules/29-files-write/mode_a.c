#include <stdio.h>

int main(void) {
    FILE* f = fopen("mode_demo.txt", "a");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Wang Fang 92\n");
    fclose(f);
    return 0;
}
