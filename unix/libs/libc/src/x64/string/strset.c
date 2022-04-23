#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strset(char * s, int c) {
    // function prototype
    char * (*libc_strset)(char * s, int c);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strset = dlsym(RTLD_NEXT, "strset");
    // Executing legit function
    result = (*libc_strset)(s, c);
    fprintf(stderr, "%s strset(\"%s\", %d) = \"%s\"\n",log_message, s, c, result);
    return result;
}
