#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strstr(const char * haystack, const char * needle) {
    // function prototype
    char * (*libc_strstr)(const char * haystack, const char * needle);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strstr = dlsym(RTLD_NEXT, "strstr");
    // Executing legit function
    result = (*libc_strstr)(haystack, needle);
    fprintf(stderr, "%s strstr(\"%s\", \"%s\") = \"%s\"\n",log_message, haystack, needle, result);
    return result;
}
