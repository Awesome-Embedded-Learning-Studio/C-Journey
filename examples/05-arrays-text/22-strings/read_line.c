#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20];
    printf("名字：");
    fgets(name, sizeof(name), stdin);
    printf("带换行量出来是 %zu 个字符\n", strlen(name));
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
    printf("去了换行是 %s，%zu 个字符\n", name, strlen(name));
    return 0;
}
