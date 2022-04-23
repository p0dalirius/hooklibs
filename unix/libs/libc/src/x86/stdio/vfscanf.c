#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vfscanf(FILE * stream, const char * format, va_list ap) {
    // function prototype
    int (*libc_vfscanf)(FILE * stream, const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vfscanf = dlsym(RTLD_NEXT, "vfscanf");
    // Executing legit function
    result = (*libc_vfscanf)(stream, format, ap);
    fprintf(stderr, "%s vfscanf(%p, \"%s\", %p) = %d\n",log_message, stream, format, ap, result);
    return result;
}
