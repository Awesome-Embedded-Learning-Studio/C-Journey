#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int left = 0;
    printf("请输入两个整数：");
    scanf("%d %d", &a, &b);
    left = getchar();
    printf("留在输入里的字符，编号是 %d\n", left);
    return 0;
}
