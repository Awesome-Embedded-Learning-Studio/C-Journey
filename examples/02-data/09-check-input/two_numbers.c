#include <stdio.h>

int main(void) {
    int left = 0;
    int right = 0;
    int count = 0;

    printf("请输入两个整数：\n");
    count = scanf("%d %d", &left, &right);
    printf("scanf 的返回值：%d\n", count);
    printf("left 的值：%d，right 的值：%d\n", left, right);
    return 0;
}
