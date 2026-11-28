#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* pi = a;
    char text[] = "abcd";
    char* pc = text;

    printf("int 指针 pi 在 %p，pi + 1 在 %p\n", (void*)pi, (void*)(pi + 1));
    printf("两个地址差 %td 个字节\n", (char*)(pi + 1) - (char*)pi);
    printf("char 指针 pc 在 %p，pc + 1 在 %p\n", (void*)pc, (void*)(pc + 1));
    printf("两个地址差 %td 个字节\n", (pc + 1) - pc);
    printf("sizeof(int) 是 %zu，sizeof(char) 是 %zu\n", sizeof(int), sizeof(char));

    return 0;
}
