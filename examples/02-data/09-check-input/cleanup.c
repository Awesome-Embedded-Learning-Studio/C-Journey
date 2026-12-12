#include <stdio.h>

int main(void) {
    int age = 0;
    char letter = 0;
    printf("请输入一个整数：");
    scanf("%d", &age);
    getchar();
    printf("请输入一个字母：");
    scanf("%c", &letter);
    printf("读到的是 %c，编号是 %d\n", letter, letter);
    return 0;
}
