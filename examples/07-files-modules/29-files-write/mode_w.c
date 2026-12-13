#include <stdio.h>

int main(void) {
    FILE* f = fopen("mode_demo.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Li Lei 78\n");
    fclose(f);
    return 0;
}
