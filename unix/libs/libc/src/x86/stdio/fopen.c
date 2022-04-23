#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
FILE * fopen(const char * pathname, const char * mode) {
    // function prototype
    FILE * (*libc_fopen)(const char * pathname, const char * mode);
    // function return value
    FILE * result = 0;
    // resolving function from actual libc
    libc_fopen = dlsym(RTLD_NEXT, "fopen");
    // Executing legit function
    result = (*libc_fopen)(pathname, mode);
    fprintf(stderr, "%s fopen(\"%s\", \"%s\") = %p\n",log_message, pathname, mode, result);
    return result;
}
