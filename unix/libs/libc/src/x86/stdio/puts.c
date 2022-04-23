#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int puts(const char * s) {
    // function prototype
    int (*libc_puts)(const char * s);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_puts = dlsym(RTLD_NEXT, "puts");
    // Executing legit function
    result = (*libc_puts)(s);
    fprintf(stderr, "%s puts(\"%s\") = %d\n",log_message, s, result);
    return result;
}
