#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vscanf(const char * format, va_list ap) {
    // function prototype
    int (*libc_vscanf)(const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vscanf = dlsym(RTLD_NEXT, "vscanf");
    // Executing legit function
    result = (*libc_vscanf)(format, ap);
    fprintf(stderr, "%s vscanf(\"%s\", %p) = %d\n",log_message, format, ap, result);
    return result;
}
