#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fseeko(FILE * stream, off_t offset, int whence) {
    // function prototype
    int (*libc_fseeko)(FILE * stream, off_t offset, int whence);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fseeko = dlsym(RTLD_NEXT, "fseeko");
    // Executing legit function
    result = (*libc_fseeko)(stream, offset, whence);
    fprintf(stderr, "%s fseeko(%p, %ld, %d) = %d\n",log_message, stream, offset, whence, result);
    return result;
}
