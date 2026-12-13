#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("改之前 age 是 %d\n", age);
    *p = 99;
    printf("改之后 age 是 %d\n", age);
    return 0;
}
