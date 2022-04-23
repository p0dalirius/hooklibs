#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
wint_t ungetwc(wint_t wc, FILE * stream) {
    // function prototype
    wint_t (*libc_ungetwc)(wint_t wc, FILE * stream);
    // function return value
    wint_t result = 0;
    // resolving function from actual libc
    libc_ungetwc = dlsym(RTLD_NEXT, "ungetwc");
    // Executing legit function
    result = (*libc_ungetwc)(wc, stream);
    fprintf(stderr, "%s ungetwc(%d, %p) = %d\n",log_message, wc, stream, result);
    return result;
}
