#include <stdio.h>

int main(void) {
    int n;
    int sum = 0;
    for (n = 1; n <= 100; n = n + 1) {
        sum = sum + n;
    }
    printf("总和是 %d\n", sum);
    return 0;
}
