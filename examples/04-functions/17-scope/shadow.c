/* 两个 price 各归各的花括号，里头的把外头的遮住 */
#include <stdio.h>

int main(void) {
    int price = 100;
    printf("原价是 %d\n", price);
    if (price >= 50) {
        int price = 80;
        printf("打八折的价是 %d\n", price);
    }
    printf("出了打折块，price 又是 %d\n", price);
    return 0;
}
