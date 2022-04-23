#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vwprintf(const wchar_t * format, va_list args) {
    // function prototype
    int (*libc_vwprintf)(const wchar_t * format, va_list args);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vwprintf = dlsym(RTLD_NEXT, "vwprintf");
    // Executing legit function
    result = (*libc_vwprintf)(format, args);
    fprintf(stderr, "%s vwprintf(%p, %p) = %d\n",log_message, format, args, result);
    return result;
}
