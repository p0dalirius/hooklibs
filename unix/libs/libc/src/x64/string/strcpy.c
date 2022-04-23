#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strcpy(char * dest, const char * src) {
    // function prototype
    char * (*libc_strcpy)(char * dest, const char * src);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strcpy = dlsym(RTLD_NEXT, "strcpy");
    // Executing legit function
    result = (*libc_strcpy)(dest, src);
    fprintf(stderr, "%s strcpy(\"%s\", \"%s\") = \"%s\"\n",log_message, dest, src, result);
    return result;
}
