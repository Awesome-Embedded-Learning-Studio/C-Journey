/* 练习参考答案的坏版：average 的除数写成了 count - 1，好的驱动应当把它抓出来 */
#include <stdio.h>

double average(int sum, int count) {
    if (count == 0) {
        return 0.0;
    }
    return sum * 1.0 / (count - 1);
}

int check_average(int sum, int count, double got, double expected) {
    if (got != expected) {
        printf("average(%d, %d) 算出来 %.1f，期望 %.1f\n", sum, count, got, expected);
        return 1;
    }
    return 0;
}

int main(void) {
    int checks = 0;
    int failures = 0;
    failures = failures + check_average(0, 0, average(0, 0), 0.0);
    failures = failures + check_average(0, 6, average(0, 6), 0.0);
    failures = failures + check_average(180, 3, average(180, 3), 60.0);
    checks = 3;
    if (failures == 0) {
        printf("%d 项检查都过了。\n", checks);
        return 0;
    }
    printf("%d 项检查里有 %d 项不对。\n", checks, failures);
    return 1;
}
