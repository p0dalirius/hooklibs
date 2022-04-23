#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
wint_t putwc(wchar_t wc, FILE * stream) {
    // function prototype
    wint_t (*libc_putwc)(wchar_t wc, FILE * stream);
    // function return value
    wint_t result = 0;
    // resolving function from actual libc
    libc_putwc = dlsym(RTLD_NEXT, "putwc");
    // Executing legit function
    result = (*libc_putwc)(wc, stream);
    fprintf(stderr, "%s putwc(%ld, %p) = %d\n",log_message, wc, stream, result);
    return result;
}
