#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* p = a;

    printf("a 从 %p 开始\n", (void*)a);
    printf("&a[0] 是 %p\n", (void*)&a[0]);
    printf("p 里装的是 %p\n", (void*)p);
    printf("a 和 &a[0] 相等吗：%s\n", a == &a[0] ? "相等" : "不相等");

    return 0;
}
