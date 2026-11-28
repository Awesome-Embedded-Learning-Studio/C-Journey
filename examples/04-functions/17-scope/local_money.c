#include <stdio.h>

void spend(void) {
    int money = 100;
    money = money - 30;
    printf("函数里剩 %d 元\n", money);
}

int main(void) {
    int money = 100;
    spend();
    printf("main 里还是 %d 元\n", money);
    return 0;
}
