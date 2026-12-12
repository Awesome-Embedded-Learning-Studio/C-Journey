/* 每回调用 add_one，它手里的 n 都是重新出生的一份 */
#include <stdio.h>

void add_one(void) {
    int n = 0;
    n = n + 1;
    printf("这一回进函数，n 是 %d\n", n);
}

int main(void) {
    add_one();
    add_one();
    add_one();
    return 0;
}
