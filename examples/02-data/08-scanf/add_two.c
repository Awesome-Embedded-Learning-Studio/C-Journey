#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;

    printf("请给我两个整数，一行一个：\n");
    scanf("%d", &a);
    scanf("%d", &b);
    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
