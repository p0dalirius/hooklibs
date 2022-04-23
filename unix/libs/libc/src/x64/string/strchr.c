#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strchr(const char * s, int c) {
    // function prototype
    char * (*libc_strchr)(const char * s, int c);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strchr = dlsym(RTLD_NEXT, "strchr");
    // Executing legit function
    result = (*libc_strchr)(s, c);
    fprintf(stderr, "%s strchr(\"%s\", %d) = \"%s\"\n",log_message, s, c, result);
    return result;
}
