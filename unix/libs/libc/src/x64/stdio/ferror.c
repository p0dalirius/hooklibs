#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int ferror(FILE * stream) {
    // function prototype
    int (*libc_ferror)(FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_ferror = dlsym(RTLD_NEXT, "ferror");
    // Executing legit function
    result = (*libc_ferror)(stream);
    fprintf(stderr, "%s ferror(%p) = %d\n",log_message, stream, result);
    return result;
}
