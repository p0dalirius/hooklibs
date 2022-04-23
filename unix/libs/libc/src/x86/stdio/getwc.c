#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
wint_t getwc(FILE * stream) {
    // function prototype
    wint_t (*libc_getwc)(FILE * stream);
    // function return value
    wint_t result = 0;
    // resolving function from actual libc
    libc_getwc = dlsym(RTLD_NEXT, "getwc");
    // Executing legit function
    result = (*libc_getwc)(stream);
    fprintf(stderr, "%s getwc(%p) = %d\n",log_message, stream, result);
    return result;
}
