#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8] = "Li Lei";
    char short_name[] = "Li";
    char roomy[8] = "Li";

    printf("name：sizeof %zu，strlen %zu\n", sizeof(name), strlen(name));
    printf("short_name：sizeof %zu，strlen %zu\n", sizeof(short_name), strlen(short_name));
    printf("roomy：sizeof %zu，strlen %zu\n", sizeof(roomy), strlen(roomy));

    return 0;
}
