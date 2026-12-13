#include <stdio.h>

int main(void) {
    int scores[] = {98, 85, 72};
    int count = 3;

    FILE* out = fopen("unit.txt", "w");
    if (out == NULL) {
        printf("unit.txt 打不开，程序停下。\n");
        return 1;
    }

    for (int i = 0; i < count; i = i + 1) {
        fprintf(out, "%d\n", scores[i]);
    }

    fclose(out);
    return 0;
}
