#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int setvbuf(FILE * stream, char * buf, int mode, size_t size) {
    // function prototype
    int (*libc_setvbuf)(FILE * stream, char * buf, int mode, size_t size);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_setvbuf = dlsym(RTLD_NEXT, "setvbuf");
    // Executing legit function
    result = (*libc_setvbuf)(stream, buf, mode, size);
    fprintf(stderr, "%s setvbuf(%p, \"%s\", %d, %zu) = %d\n",log_message, stream, buf, mode, size, result);
    return result;
}
