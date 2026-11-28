#include <stdio.h>

int add(int a, int b) {
    int result = a + b;
    return result;
}

int main(void) {
    int sum = add(3, 4);

    printf("3 加 4 是 %d\n", sum);
    printf("10 加 20 是 %d\n", add(10, 20));

    return 0;
}
