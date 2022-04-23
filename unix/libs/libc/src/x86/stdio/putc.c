#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int putc(int c, FILE * stream) {
    // function prototype
    int (*libc_putc)(int c, FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_putc = dlsym(RTLD_NEXT, "putc");
    // Executing legit function
    result = (*libc_putc)(c, stream);
    fprintf(stderr, "%s putc(%d, %p) = %d\n",log_message, c, stream, result);
    return result;
}
