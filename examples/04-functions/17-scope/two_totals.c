#include <stdio.h>

void add_three(void) {
    int total = 0;
    total = total + 3;
    printf("add_three 的 total 是 %d\n", total);
}

void add_five(void) {
    int total = 0;
    total = total + 5;
    printf("add_five 的 total 是 %d\n", total);
}

int main(void) {
    add_three();
    add_five();
    add_three();
    return 0;
}
