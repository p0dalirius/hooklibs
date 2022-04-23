#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vsnprintf(char * str, size_t size, const char * format, va_list ap) {
    // function prototype
    int (*libc_vsnprintf)(char * str, size_t size, const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vsnprintf = dlsym(RTLD_NEXT, "vsnprintf");
    // Executing legit function
    result = (*libc_vsnprintf)(str, size, format, ap);
    fprintf(stderr, "%s vsnprintf(\"%s\", %zu, \"%s\", %p) = %d\n",log_message, str, size, format, ap, result);
    return result;
}
