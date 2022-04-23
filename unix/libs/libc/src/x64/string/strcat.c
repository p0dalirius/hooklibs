#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strcat(char * dest, const char * src) {
    // function prototype
    char * (*libc_strcat)(char * dest, const char * src);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strcat = dlsym(RTLD_NEXT, "strcat");
    // Executing legit function
    result = (*libc_strcat)(dest, src);
    fprintf(stderr, "%s strcat(\"%s\", \"%s\") = \"%s\"\n",log_message, dest, src, result);
    return result;
}
