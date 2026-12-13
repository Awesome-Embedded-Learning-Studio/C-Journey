#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8];
    char full[] = "Maximilian";
    int written = snprintf(name, sizeof(name), "%s", full);
    printf("存下的是 %s\n", name);
    printf("本该写 %d 个字符，strlen 数出来是 %zu\n", written, strlen(name));
    return 0;
}
