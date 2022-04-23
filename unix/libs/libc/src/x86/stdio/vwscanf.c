#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vwscanf(const wchar_t * restrict format, va_list arg) {
    // function prototype
    int (*libc_vwscanf)(const wchar_t * restrict format, va_list arg);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vwscanf = dlsym(RTLD_NEXT, "vwscanf");
    // Executing legit function
    result = (*libc_vwscanf)(format, arg);
    fprintf(stderr, "%s vwscanf(%p, %p) = %d\n",log_message, format, arg, result);
    return result;
}
