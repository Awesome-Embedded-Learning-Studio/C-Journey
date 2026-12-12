/* static 的格子只在头一回进函数时存入，从那时活到程序收场 */
#include <stdio.h>

void greet(void) {
    static int times = 0;
    times = times + 1;
    printf("第 %d 次打招呼\n", times);
}

int main(void) {
    greet();
    greet();
    greet();
    return 0;
}
