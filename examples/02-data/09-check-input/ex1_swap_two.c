#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int t = 0;
    printf("请输入两个整数：");
    scanf("%d %d", &a, &b);
    printf("交换前：a 是 %d，b 是 %d\n", a, b);
    t = a;
    a = b;
    b = t;
    printf("交换后：a 是 %d，b 是 %d\n", a, b);
    return 0;
}
