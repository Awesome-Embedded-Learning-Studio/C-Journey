#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int sum = 0;

    for (int i = 0; i < 10; i++) {
        int* p = malloc(sizeof *p);
        *p = i + 1;
        sum += *p;
    }

    printf("十个数加起来是 %d\n", sum);

    return 0;
}
