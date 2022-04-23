#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vswprintf(wchar_t * restrict s, size_t n, const wchar_t * restrict format, va_list arg) {
    // function prototype
    int (*libc_vswprintf)(wchar_t * restrict s, size_t n, const wchar_t * restrict format, va_list arg);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vswprintf = dlsym(RTLD_NEXT, "vswprintf");
    // Executing legit function
    result = (*libc_vswprintf)(s, n, format, arg);
    fprintf(stderr, "%s vswprintf(%p, %zu, %p, %p) = %d\n",log_message, s, n, format, arg, result);
    return result;
}
