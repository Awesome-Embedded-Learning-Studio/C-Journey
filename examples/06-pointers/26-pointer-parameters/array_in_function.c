#include <stdio.h>

void double_all(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = a[i] * 2;
    }
}

void show_size(int* a) {
    printf("函数里 sizeof(a) 是 %zu 个字节\n", sizeof(a));
}

int sum_all(int* a, int n) {
    int total = 0;

    for (int i = 0; i < n; i++) {
        total = total + a[i];
    }

    return total;
}

int main(void) {
    int scores[] = {92, 88, 90, 76, 85};
    int count = sizeof(scores) / sizeof(scores[0]);

    printf("main 里 sizeof(scores) 是 %zu 个字节\n", sizeof(scores));
    printf("调用之前：");
    for (int i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");

    show_size(scores);
    double_all(scores, count);

    printf("调用之后：");
    for (int i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");

    printf("加起来是 %d\n", sum_all(scores, count));

    return 0;
}
