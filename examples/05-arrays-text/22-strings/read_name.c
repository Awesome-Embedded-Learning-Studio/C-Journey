#include <stdio.h>

int main(void) {
    char name[20];
    char again[20];
    printf("名字：");
    scanf("%19s", name);
    printf("存下的是 %s\n", name);
    printf("再读一个：");
    scanf("%19s", again);
    printf("第二个是 %s\n", again);
    return 0;
}
