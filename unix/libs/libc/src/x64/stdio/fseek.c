#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fseek(FILE * stream, long offset, int whence) {
    // function prototype
    int (*libc_fseek)(FILE * stream, long offset, int whence);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fseek = dlsym(RTLD_NEXT, "fseek");
    // Executing legit function
    result = (*libc_fseek)(stream, offset, whence);
    fprintf(stderr, "%s fseek(%p, %ld, %d) = %d\n",log_message, stream, offset, whence, result);
    return result;
}
