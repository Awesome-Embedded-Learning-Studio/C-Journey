#include <stdio.h>

int main(void) {
    int rows = 0;
    int got = 0;
    printf("请输入行数：");
    got = scanf("%d", &rows);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    for (int r = 1; r <= rows; r = r + 1) {
        for (int c = 1; c <= rows; c = c + 1) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
