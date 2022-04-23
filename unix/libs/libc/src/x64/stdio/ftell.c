#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
long ftell(FILE * stream) {
    // function prototype
    long (*libc_ftell)(FILE * stream);
    // function return value
    long result = 0;
    // resolving function from actual libc
    libc_ftell = dlsym(RTLD_NEXT, "ftell");
    // Executing legit function
    result = (*libc_ftell)(stream);
    fprintf(stderr, "%s ftell(%p) = %ld\n",log_message, stream, result);
    return result;
}
