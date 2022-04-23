#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fflush(FILE * stream) {
    // function prototype
    int (*libc_fflush)(FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fflush = dlsym(RTLD_NEXT, "fflush");
    // Executing legit function
    result = (*libc_fflush)(stream);
    fprintf(stderr, "%s fflush(%p) = %d\n",log_message, stream, result);
    return result;
}
