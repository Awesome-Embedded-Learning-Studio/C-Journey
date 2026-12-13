#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8] = "Li Lei";
    char packed[] = "Li";
    char roomy[8] = "Li";
    printf("name：占 %zu，strlen 是 %zu\n", sizeof(name), strlen(name));
    printf("packed：占 %zu，strlen 是 %zu\n", sizeof(packed), strlen(packed));
    printf("roomy：占 %zu，strlen 是 %zu\n", sizeof(roomy), strlen(roomy));
    return 0;
}
