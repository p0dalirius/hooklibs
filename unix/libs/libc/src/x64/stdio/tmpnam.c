#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * tmpnam(char * s) {
    // function prototype
    char * (*libc_tmpnam)(char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_tmpnam = dlsym(RTLD_NEXT, "tmpnam");
    // Executing legit function
    result = (*libc_tmpnam)(s);
    fprintf(stderr, "%s tmpnam(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
