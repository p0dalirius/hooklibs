#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
off_t ftello(FILE * stream) {
    // function prototype
    off_t (*libc_ftello)(FILE * stream);
    // function return value
    off_t result = 0;
    // resolving function from actual libc
    libc_ftello = dlsym(RTLD_NEXT, "ftello");
    // Executing legit function
    result = (*libc_ftello)(stream);
    fprintf(stderr, "%s ftello(%p) = %td\n",log_message, stream, result);
    return result;
}
