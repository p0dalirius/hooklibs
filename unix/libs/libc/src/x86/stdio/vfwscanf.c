#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vfwscanf(FILE * restrict stream, const wchar_t * restrict format, va_list arg) {
    // function prototype
    int (*libc_vfwscanf)(FILE * restrict stream, const wchar_t * restrict format, va_list arg);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vfwscanf = dlsym(RTLD_NEXT, "vfwscanf");
    // Executing legit function
    result = (*libc_vfwscanf)(stream, format, arg);
    fprintf(stderr, "%s vfwscanf(%p, %p, %p) = %d\n",log_message, stream, format, arg, result);
    return result;
}
