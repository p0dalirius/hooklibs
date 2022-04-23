#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strdup(const char * s) {
    // function prototype
    char * (*libc_strdup)(const char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strdup = dlsym(RTLD_NEXT, "strdup");
    // Executing legit function
    result = (*libc_strdup)(s);
    fprintf(stderr, "%s strdup(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
