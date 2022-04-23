#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
size_t strlen(const char * s) {
    // function prototype
    size_t (*libc_strlen)(const char * s);
    // function return value
    size_t result = 0;
    // resolving function from actual libc
    libc_strlen = dlsym(RTLD_NEXT, "strlen");
    // Executing legit function
    result = (*libc_strlen)(s);
    fprintf(stderr, "%s strlen(\"%s\") = %zu\n",log_message, s, result);
    return result;
}
