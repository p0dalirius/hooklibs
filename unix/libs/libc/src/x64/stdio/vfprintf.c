#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vfprintf(FILE * stream, const char * format, va_list ap) {
    // function prototype
    int (*libc_vfprintf)(FILE * stream, const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vfprintf = dlsym(RTLD_NEXT, "vfprintf");
    // Executing legit function
    result = (*libc_vfprintf)(stream, format, ap);
    fprintf(stderr, "%s vfprintf(%p, \"%s\", %p) = %d\n",log_message, stream, format, ap, result);
    return result;
}
