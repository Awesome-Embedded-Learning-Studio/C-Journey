#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};

    printf("整条记录的地址是 %p\n", (void*)&a);
    printf("name 的地址是 %p\n", (void*)&a.name);
    printf("score 的地址是 %p\n", (void*)&a.score);
    printf("两个地址隔着 %ld 个字节\n", (long)((char*)&a.score - (char*)&a.name));
    printf("整条记录占 %zu 个字节，name 占 %zu，score 占 %zu\n", sizeof(a), sizeof(a.name),
           sizeof(a.score));
    return 0;
}
