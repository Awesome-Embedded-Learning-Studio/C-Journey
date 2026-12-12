#include <stdio.h>

int main(void) {
    int age = 25;
    printf("今年 %d 岁\n", age);
    age = 26;
    printf("过了年，%d 岁\n", age);
    age = age + 1;
    printf("再过一年，%d 岁\n", age);
    return 0;
}
