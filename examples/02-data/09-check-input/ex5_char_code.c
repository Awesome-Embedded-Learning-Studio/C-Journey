#include <stdio.h>

int main(void) {
    char letter = 0;
    printf("请输入一个字符：");
    scanf("%c", &letter);
    printf("收到的是 %c，编号是 %d\n", letter, letter);
    return 0;
}
