#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strtok(char * str, const char * delim) {
    // function prototype
    char * (*libc_strtok)(char * str, const char * delim);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strtok = dlsym(RTLD_NEXT, "strtok");
    // Executing legit function
    result = (*libc_strtok)(str, delim);
    fprintf(stderr, "%s strtok(\"%s\", \"%s\") = \"%s\"\n",log_message, str, delim, result);
    return result;
}
