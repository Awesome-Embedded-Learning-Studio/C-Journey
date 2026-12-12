#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char* rows[4] = {"85", "85.5", "abc", "99999999999999999999999"};

    for (int i = 0; i < 4; i = i + 1) {
        char* p = rows[i];
        char* end;
        errno = 0;
        long n = strtol(p, &end, 10);

        if (end == p) {
            printf("“%s”：一个字符都没转成。\n", p);
        } else if (*end != '\0') {
            printf("“%s”：转出来的是 %ld，后面还挂着“%s”。\n", p, n, end);
        } else if (errno == ERANGE) {
            printf("“%s”：数太大了，long 装不下。\n", p);
        } else {
            printf("“%s”：干干净净的 %ld。\n", p, n);
        }
    }

    return 0;
}
