#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20];
    printf("名字：");
    fgets(name, sizeof(name), stdin);
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
    len = strlen(name);
    printf("%s 有 %zu 个字符\n", name, len);
    for (int i = (int)len - 1; i >= 0; i = i - 1) {
        printf("%c", name[i]);
    }
    printf("\n");
    return 0;
}
