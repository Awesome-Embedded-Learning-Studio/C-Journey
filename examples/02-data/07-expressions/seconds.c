#include <stdio.h>

int main(void) {
    int total = 367;
    int minutes = total / 60;
    int seconds = total % 60;

    printf("%d 秒 = %d 分 %d 秒\n", total, minutes, seconds);

    return 0;
}
