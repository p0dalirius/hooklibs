#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strlwr(char * s) {
    // function prototype
    char * (*libc_strlwr)(char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strlwr = dlsym(RTLD_NEXT, "strlwr");
    // Executing legit function
    result = (*libc_strlwr)(s);
    fprintf(stderr, "%s strlwr(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
