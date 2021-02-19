#include <stdio.h>
#include <string.h>

int main(int argc, char const *argv[]) {
    char * a = "aaa";
    char * b = "bbbb";

    if (strcmp(a, b) == 0) {
        printf("Test 1 %d", 17);
    } else {
        printf("Test 2 %s", "True");
    }
    return 0;
}
