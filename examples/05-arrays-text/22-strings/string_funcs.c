#include <stdio.h>
#include <string.h>

int main(void) {
    char cmd[16];
    strcpy(cmd, "hello");
    printf("strcpy 装进去的是 %s\n", cmd);
    strcat(cmd, ".c");
    printf("strcat 接上去的是 %s\n", cmd);
    printf("strlen 数出来是 %zu 个字符\n", strlen(cmd));

    char a[8] = "Li";
    char b[8] = "Wang";
    printf("strcmp(Li, Wang) 是 %d\n", strcmp(a, b));
    printf("strcmp(Wang, Li) 是 %d\n", strcmp(b, a));
    printf("strcmp(Li, Li) 是 %d\n", strcmp(a, a));
    return 0;
}
