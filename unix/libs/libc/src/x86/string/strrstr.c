#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strrstr(const char * str1, const char * str2) {
    // function prototype
    char * (*libc_strrstr)(const char * str1, const char * str2);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strrstr = dlsym(RTLD_NEXT, "strrstr");
    // Executing legit function
    result = (*libc_strrstr)(str1, str2);
    fprintf(stderr, "%s strrstr(\"%s\", \"%s\") = \"%s\"\n",log_message, str1, str2, result);
    return result;
}
