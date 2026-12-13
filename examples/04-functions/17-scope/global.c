/* balance 写在函数外头，每个函数都能动它；charge 写错了算式，编译器一声不吭 */
#include <stdio.h>

int balance = 500;

void deposit(int amount) {
    balance = balance + amount;
}

/* 本意是扣掉 amount，写的时候把八折的数直接存回了 balance */
void charge(int amount) {
    balance = amount * 8 / 10;
    printf("这一笔花了 %d\n", amount);
}

int main(void) {
    deposit(200);
    charge(100);
    printf("余额是 %d\n", balance);
    return 0;
}
