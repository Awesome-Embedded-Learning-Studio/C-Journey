#include <stdio.h>

int main(void) {
    int age = 25;
    int* p = &age;

    printf("改之前，age 是 %d\n", age);
    *p = 30;
    printf("改之后，age 是 %d\n", age);

    return 0;
}
