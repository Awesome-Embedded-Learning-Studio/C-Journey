/* 算平均分的函数：count 是 0 的情形提前 return */
#include <stdio.h>

double average(int sum, int count) {
    if (count == 0) {
        printf("一个成绩都没有，平均分没得算。\n");
        return 0.0;
    }
    return sum * 1.0 / count;
}

int main(void) {
    printf("期中的平均分是 %.1f\n", average(244, 3));
    printf("空表的平均分是 %.1f\n", average(0, 0));
    return 0;
}
