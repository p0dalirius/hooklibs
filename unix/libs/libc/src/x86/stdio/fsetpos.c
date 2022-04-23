#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fsetpos(FILE * stream, const fpos_t * pos) {
    // function prototype
    int (*libc_fsetpos)(FILE * stream, const fpos_t * pos);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fsetpos = dlsym(RTLD_NEXT, "fsetpos");
    // Executing legit function
    result = (*libc_fsetpos)(stream, pos);
    fprintf(stderr, "%s fsetpos(%p, %p) = %d\n",log_message, stream, pos, result);
    return result;
}
