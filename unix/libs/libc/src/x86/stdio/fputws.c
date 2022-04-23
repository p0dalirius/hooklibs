#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fputws(const wchar_t * ws, FILE * stream) {
    // function prototype
    int (*libc_fputws)(const wchar_t * ws, FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fputws = dlsym(RTLD_NEXT, "fputws");
    // Executing legit function
    result = (*libc_fputws)(ws, stream);
    fprintf(stderr, "%s fputws(%p, %p) = %d\n",log_message, ws, stream, result);
    return result;
}
