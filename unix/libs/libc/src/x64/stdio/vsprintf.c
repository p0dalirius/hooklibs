#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int vsprintf(char * str, const char * format, va_list ap) {
    // function prototype
    int (*libc_vsprintf)(char * str, const char * format, va_list ap);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_vsprintf = dlsym(RTLD_NEXT, "vsprintf");
    // Executing legit function
    result = (*libc_vsprintf)(str, format, ap);
    fprintf(stderr, "%s vsprintf(\"%s\", \"%s\", %p) = %d\n",log_message, str, format, ap, result);
    return result;
}
