#include <stdio.h>

int read_sum(void) {
    int first = 0;
    int second = 0;

    printf("两个整数，空格隔开：\n");
    if (scanf("%d %d", &first, &second) != 2) {
        printf("没读到两个数，我按 0 算\n");
    }
    return first + second;
}

int main(void) {
    int total = read_sum();

    printf("它们的和是 %d\n", total);
    return 0;
}
