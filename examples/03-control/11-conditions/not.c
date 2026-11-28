#include <stdio.h>

int main(void) {
    int has_ticket = 0;

    printf("has_ticket 的值：%d\n", has_ticket);
    printf("!has_ticket 的值：%d\n", !has_ticket);

    if (!has_ticket) {
        printf("手里没有票，去买一张。\n");
    }

    return 0;
}
