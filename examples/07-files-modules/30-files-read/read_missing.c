#include <stdio.h>

int main(void) {
    int x = 0;
    FILE* fp = fopen("missing.txt", "r");

    printf("程序以为文件打开了，准备读第一个数\n");
    fscanf(fp, "%d", &x);
    printf("读到了 %d\n", x);

    fclose(fp);

    return 0;
}
