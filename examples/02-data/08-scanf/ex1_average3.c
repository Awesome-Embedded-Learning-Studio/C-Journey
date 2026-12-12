#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int c = 0;
    printf("请输入三个整数，用空格隔开：");
    scanf("%d %d %d", &a, &b, &c);
    printf("平均分是 %.2f\n", (a + b + c) / 3.0);
    return 0;
}
