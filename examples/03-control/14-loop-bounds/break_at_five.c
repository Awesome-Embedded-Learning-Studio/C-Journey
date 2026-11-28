#include <stdio.h>

int main(void) {
    int number = 0;

    for (number = 1; number <= 10; number++) {
        if (number == 5) {
            printf("碰到 5，整个循环结束\n");
            break;
        }
        printf("数到 %d\n", number);
    }

    printf("退出时 number 是 %d\n", number);
    return 0;
}
