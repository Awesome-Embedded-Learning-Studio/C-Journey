#include <stdio.h>

void print_report(int count, int sum, int max) {
    double average = 0.0;
    if (count > 0) {
        average = (double)sum / count;
    }
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
}

int main(void) {
    int score = 0;
    int count = 0;
    int sum = 0;
    int max = 0;
    int got = 0;
    printf("请输入成绩（0 到 100，输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (score < 0 || score > 100) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    print_report(count, sum, max);
    return 0;
}
