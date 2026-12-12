#include <stdio.h>
#include <string.h>

int main(void) {
    char a[20];
    char b[20];
    printf("头一个单词：");
    scanf("%19s", a);
    printf("第二个单词：");
    scanf("%19s", b);
    if (strcmp(a, b) <= 0) {
        printf("排前面的是 %s\n", a);
    } else {
        printf("排前面的是 %s\n", b);
    }
    return 0;
}
