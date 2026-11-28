#include <stdio.h>

int main(void) {
    FILE* fp = fopen("numbers.txt", "r");

    if (fp == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    int x = 0;
    int count = 0;
    int total = 0;

    while (fscanf(fp, "%d", &x) == 1) {
        count = count + 1;
        total = total + x;
        printf("第 %d 个数是 %d\n", count, x);
    }

    int n = fscanf(fp, "%d", &x);
    printf("循环停下以后又读了一次，fscanf 交回 %d\n", n);
    printf("一共读到 %d 个数，加起来是 %d\n", count, total);
    printf("feof 交回 %d，ferror 交回 %d\n", feof(fp) != 0, ferror(fp) != 0);

    fclose(fp);

    return 0;
}
