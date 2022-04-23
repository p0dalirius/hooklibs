#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
wchar_t * fgetws(wchar_t * ws, int n, FILE * stream) {
    // function prototype
    wchar_t * (*libc_fgetws)(wchar_t * ws, int n, FILE * stream);
    // function return value
    wchar_t * result = 0;
    // resolving function from actual libc
    libc_fgetws = dlsym(RTLD_NEXT, "fgetws");
    // Executing legit function
    result = (*libc_fgetws)(ws, n, stream);
    fprintf(stderr, "%s fgetws(%p, %d, %p)%p\n",log_message, ws, n, stream, result);
    return result;
}
