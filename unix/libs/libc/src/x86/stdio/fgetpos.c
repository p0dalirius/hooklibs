#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fgetpos(FILE * stream, fpos_t * pos) {
    // function prototype
    int (*libc_fgetpos)(FILE * stream, fpos_t * pos);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fgetpos = dlsym(RTLD_NEXT, "fgetpos");
    // Executing legit function
    result = (*libc_fgetpos)(stream, pos);
    fprintf(stderr, "%s fgetpos(%p, %p) = %d\n",log_message, stream, pos, result);
    return result;
}
