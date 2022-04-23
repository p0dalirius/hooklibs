#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strncpy(char * dest, const char * src, size_t n) {
    // function prototype
    char * (*libc_strncpy)(char * dest, const char * src, size_t n);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strncpy = dlsym(RTLD_NEXT, "strncpy");
    // Executing legit function
    result = (*libc_strncpy)(dest, src, n);
    fprintf(stderr, "%s strncpy(\"%s\", \"%s\", %zu) = \"%s\"\n",log_message, dest, src, n, result);
    return result;
}
