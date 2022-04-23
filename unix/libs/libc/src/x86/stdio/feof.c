#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int feof(FILE * stream) {
    // function prototype
    int (*libc_feof)(FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_feof = dlsym(RTLD_NEXT, "feof");
    // Executing legit function
    result = (*libc_feof)(stream);
    fprintf(stderr, "%s feof(%p) = %d\n",log_message, stream, result);
    return result;
}
