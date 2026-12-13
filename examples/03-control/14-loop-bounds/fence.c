#include <stdio.h>

int main(void) {
    for (int meter = 0; meter <= 100; meter = meter + 10) {
        printf("柱子立在 %d 米\n", meter);
    }
    return 0;
}
