#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fgetc(FILE * stream) {
    // function prototype
    int (*libc_fgetc)(FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fgetc = dlsym(RTLD_NEXT, "fgetc");
    // Executing legit function
    result = (*libc_fgetc)(stream);
    fprintf(stderr, "%s fgetc(%p) = %d\n",log_message, stream, result);
    return result;
}
