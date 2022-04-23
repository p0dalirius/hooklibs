#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int putchar(int c) {
    // function prototype
    int (*libc_putchar)(int c);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_putchar = dlsym(RTLD_NEXT, "putchar");
    // Executing legit function
    result = (*libc_putchar)(c);
    fprintf(stderr, "%s putchar(%d) = %d\n",log_message, c, result);
    return result;
}
