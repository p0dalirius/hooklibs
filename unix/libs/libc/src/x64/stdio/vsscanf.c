#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vsscanf(const char * str, const char * format, va_list ap) {
    // function prototype
    int (*libc_vsscanf)(const char * str, const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vsscanf = dlsym(RTLD_NEXT, "vsscanf");
    // Executing legit function
    result = (*libc_vsscanf)(str, format, ap);
    fprintf(stderr, "%s vsscanf(\"%s\", \"%s\", %p) = %d\n",log_message, str, format, ap, result);
    return result;
}
