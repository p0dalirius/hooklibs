#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strrev(char * s) {
    // function prototype
    char * (*libc_strrev)(char * s);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strrev = dlsym(RTLD_NEXT, "strrev");
    // Executing legit function
    result = (*libc_strrev)(s);
    fprintf(stderr, "%s strrev(\"%s\") = \"%s\"\n",log_message, s, result);
    return result;
}
