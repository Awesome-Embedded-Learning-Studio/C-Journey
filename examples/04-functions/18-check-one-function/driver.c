/* 第 18 章正文用的驱动程序:同一个函数喂三组输入,结果和期望值并排印 */
#include <stdio.h>

double average_wrong(int sum, int count) {
    double result = sum * 1.0 / (count - 1);
    return result;
}

int main(void) {
    double got = 0.0;
    got = average_wrong(180, 3);
    printf("average_wrong(180, 3) 算出来 %.1f,期望 60.0\n", got);
    got = average_wrong(240, 4);
    printf("average_wrong(240, 4) 算出来 %.1f,期望 60.0\n", got);
    got = average_wrong(171, 2);
    printf("average_wrong(171, 2) 算出来 %.1f,期望 85.5\n", got);
    return 0;
}
