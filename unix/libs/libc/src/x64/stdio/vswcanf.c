#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vswcanf(const wchar_t * restrict ws, const wchar_t * restrict format, va_list arg) {
    // function prototype
    int (*libc_vswcanf)(const wchar_t * restrict ws, const wchar_t * restrict format, va_list arg);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vswcanf = dlsym(RTLD_NEXT, "vswcanf");
    // Executing legit function
    result = (*libc_vswcanf)(ws, format, arg);
    fprintf(stderr, "%s vswcanf(%p, %p, %p) = %d\n",log_message, ws, format, arg, result);
    return result;
}
