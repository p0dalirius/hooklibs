#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
wint_t fgetwc(FILE * stream) {
    // function prototype
    wint_t (*libc_fgetwc)(FILE * stream);
    // function return value
    wint_t result = 0;
    // resolving function from actual libc
    libc_fgetwc = dlsym(RTLD_NEXT, "fgetwc");
    // Executing legit function
    result = (*libc_fgetwc)(stream);
    fprintf(stderr, "%s fgetwc(%p) = %d\n",log_message, stream, result);
    return result;
}
