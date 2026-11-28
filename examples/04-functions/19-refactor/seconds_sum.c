#include <stdio.h>

int main(void) {
    int hours1 = 0;
    int minutes1 = 0;
    int seconds1 = 0;
    int hours2 = 0;
    int minutes2 = 0;
    int seconds2 = 0;

    printf("第一段的时、分、秒，用空格隔开：\n");
    if (scanf("%d %d %d", &hours1, &minutes1, &seconds1) != 3) {
        printf("没有读到三个整数。\n");
        return 1;
    }

    printf("第二段的时、分、秒，用空格隔开：\n");
    if (scanf("%d %d %d", &hours2, &minutes2, &seconds2) != 3) {
        printf("没有读到三个整数。\n");
        return 1;
    }

    int first = hours1 * 3600 + minutes1 * 60 + seconds1;
    int second = hours2 * 3600 + minutes2 * 60 + seconds2;
    int sum = first + second;

    printf("%d 小时 %d 分 %d 秒 = %d 秒\n", hours1, minutes1, seconds1, first);
    printf("%d 小时 %d 分 %d 秒 = %d 秒\n", hours2, minutes2, seconds2, second);
    printf("两段合起来 %d 秒，换成分钟是 %d 分 %d 秒\n", sum, sum / 60, sum % 60);

    return 0;
}
