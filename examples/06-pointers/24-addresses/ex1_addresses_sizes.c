#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    int n = 7;
    char c = 'A';
    struct student a = {"Li Lei", 92};

    printf("int 的地址是 %p，占 %zu 个字节\n", (void*)&n, sizeof(n));
    printf("char 的地址是 %p，占 %zu 个字节\n", (void*)&c, sizeof(c));
    printf("struct student 的地址是 %p，占 %zu 个字节\n", (void*)&a, sizeof(a));
    return 0;
}
