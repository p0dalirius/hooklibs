#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int strcmpi(const char * s1, const char * s2) {
    // function prototype
    int (*libc_strcmpi)(const char * s1, const char * s2);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_strcmpi = dlsym(RTLD_NEXT, "strcmpi");
    // Executing legit function
    result = (*libc_strcmpi)(s1, s2);
    fprintf(stderr, "%s strcmpi(\"%s\", \"%s\") = %d\n",log_message, s1, s2, result);
    return result;
}
