#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vprintf(const char * format, va_list ap) {
    // function prototype
    int (*libc_vprintf)(const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vprintf = dlsym(RTLD_NEXT, "vprintf");
    // Executing legit function
    result = (*libc_vprintf)(format, ap);
    fprintf(stderr, "%s vprintf(\"%s\", %p) = %d\n",log_message, format, ap, result);
    return result;
}
