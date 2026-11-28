#include <stdio.h>

int main(void) {
    char name[8] = "Li Lei";
    char nickname[] = "Xiao Lan";

    printf("名字：%s\n", name);
    printf("外号：%s\n", nickname);
    printf("sizeof(name) 是 %zu，sizeof(nickname) 是 %zu\n", sizeof(name), sizeof(nickname));

    return 0;
}
