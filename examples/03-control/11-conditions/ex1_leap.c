#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int year = 0;
    printf("请输入一个年份：");
    if (scanf("%d", &year) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    bool by4 = year % 4 == 0;
    bool by100 = year % 100 == 0;
    bool by400 = year % 400 == 0;
    bool is_leap = (by4 && !by100) || by400;
    if (is_leap) {
        printf("%d 年是闰年。\n", year);
    } else {
        printf("%d 年不是闰年。\n", year);
    }
    return 0;
}
