#include <stdio.h>

void double_it(int n) {
    n = n * 2;
    printf("函数里 n 变成 %d\n", n);
}

int main(void) {
    int score = 10;
    double_it(score);
    printf("main 里 score 还是 %d\n", score);
    return 0;
}
