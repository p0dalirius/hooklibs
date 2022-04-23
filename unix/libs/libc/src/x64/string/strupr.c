#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strupr(char * s) {
    // function prototype
    char * (*libc_strupr)(char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strupr = dlsym(RTLD_NEXT, "strupr");
    // Executing legit function
    result = (*libc_strupr)(s);
    fprintf(stderr, "%s strupr(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
