#include <stdio.h>

int main(void) {
    char name[8] = "Li Lei";
    char city[] = "Hangzhou";
    printf("名字：%s\n", name);
    printf("城市：%s\n", city);
    printf("name 占 %zu 个字节，city 占 %zu 个字节\n", sizeof(name), sizeof(city));
    return 0;
}
