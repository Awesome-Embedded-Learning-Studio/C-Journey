#include <stdio.h>
#include <string.h>

int main(void) {
    FILE* f = fopen("long_name.txt", "r");
    if (f == NULL) {
        perror("long_name.txt");
        return 1;
    }

    char line[32];
    while (fgets(line, sizeof(line), f) != NULL) {
        int length = strlen(line);
        if (line[length - 1] == '\n') {
            printf("这一段长 %d，末尾是换行：%s", length, line);
        } else {
            printf("这一段长 %d，末尾没有换行：%s\n", length, line);
        }
    }

    fclose(f);
    return 0;
}
