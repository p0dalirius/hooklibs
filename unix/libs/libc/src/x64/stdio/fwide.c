#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fwide(FILE * stream, int mode) {
    // function prototype
    int (*libc_fwide)(FILE * stream, int mode);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fwide = dlsym(RTLD_NEXT, "fwide");
    // Executing legit function
    result = (*libc_fwide)(stream, mode);
    fprintf(stderr, "%s fwide(%p, %d) = %d\n",log_message, stream, mode, result);
    return result;
}
