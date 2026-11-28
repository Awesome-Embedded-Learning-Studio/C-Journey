#include <stdio.h>

int main(void) {
    FILE* fp = fopen("missing.txt", "r");

    if (fp == NULL) {
        printf("打不开 missing.txt，程序停在这里\n");
        return 1;
    }

    int x = 0;
    fscanf(fp, "%d", &x);
    printf("读到了 %d\n", x);

    fclose(fp);

    return 0;
}
