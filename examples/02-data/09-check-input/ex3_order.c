#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int c = 0;
    printf("请输入三个整数：");
    scanf("%d %d %d", &a, &b, &c);
    printf("(%d + %d) * %d = %d\n", a, b, c, (a + b) * c);
    printf("%d + %d * %d = %d\n", a, b, c, a + b * c);
    return 0;
}
