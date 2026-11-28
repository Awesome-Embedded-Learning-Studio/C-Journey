#include <stdio.h>

int main(void) {
    int age = 16;
    int has_ticket = 1;

    if (age >= 18 && has_ticket) {
        printf("两个条件都成立，放你进去。\n");
    } else {
        printf("两个条件没有都成立，拦住你。\n");
    }

    if (age < 18 || has_ticket) {
        printf("至少有一个条件成立，也放你进去。\n");
    } else {
        printf("两个条件都不成立，拦住你。\n");
    }

    return 0;
}
