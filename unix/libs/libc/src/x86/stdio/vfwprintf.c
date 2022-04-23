#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vfwprintf(FILE * stream, const wchar_t * format, va_list args) {
    // function prototype
    int (*libc_vfwprintf)(FILE * stream, const wchar_t * format, va_list args);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vfwprintf = dlsym(RTLD_NEXT, "vfwprintf");
    // Executing legit function
    result = (*libc_vfwprintf)(stream, format, args);
    fprintf(stderr, "%s vfwprintf(%p, %p, %p) = %d\n",log_message, stream, format, args, result);
    return result;
}
