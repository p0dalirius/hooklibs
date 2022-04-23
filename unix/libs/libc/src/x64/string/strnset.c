#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strnset(char * s, int c) {
    // function prototype
    char * (*libc_strnset)(char * s, int c);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strnset = dlsym(RTLD_NEXT, "strnset");
    // Executing legit function
    result = (*libc_strnset)(s, c);
    fprintf(stderr, "%s strnset(\"%s\", %d) = \"%s\"\n",log_message, s, c, result);
    return result;
}
