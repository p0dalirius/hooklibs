#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * gets(char * s) {
    // function prototype
    char * (*libc_gets)(char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_gets = dlsym(RTLD_NEXT, "gets");
    // Executing legit function
    result = (*libc_gets)(s);
    fprintf(stderr, "%s gets(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
