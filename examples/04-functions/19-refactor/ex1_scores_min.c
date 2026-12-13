/* 练习参考答案：在 scores.c 的函数版上添了最低分，第一次更新时 min 直接拿分数本身 */
#include <stdio.h>

int score_ok(int score) {
    if (score >= 0 && score <= 100) {
        return 1;
    }
    return 0;
}

int updated_count(int count) {
    return count + 1;
}

int updated_sum(int sum, int score) {
    return sum + score;
}

int max_of(int a, int b) {
    if (a >= b) {
        return a;
    }
    return b;
}

int min_of(int a, int b) {
    if (a <= b) {
        return a;
    }
    return b;
}

void print_report(int count, int sum, int max, int min) {
    double average = 0.0;
    if (count > 0) {
        average = (double)sum / count;
    }
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
    printf("最低分：%d\n", min);
}

int main(void) {
    int score = 0;
    int count = 0;
    int sum = 0;
    int max = 0;
    int min = 0;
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
        if (!score_ok(score)) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        count = updated_count(count);
        sum = updated_sum(sum, score);
        max = max_of(max, score);
        if (count == 1) {
            min = score;
        } else {
            min = min_of(min, score);
        }
    }
    print_report(count, sum, max, min);
    return 0;
}
