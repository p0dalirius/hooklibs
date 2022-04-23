#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
FILE * freopen(const char * pathname, const char * mode, FILE * stream) {
    // function prototype
    FILE * (*libc_freopen)(const char * pathname, const char * mode, FILE * stream);
    // function return value
    FILE * result = 0;
    // resolving function from actual libc
    libc_freopen = dlsym(RTLD_NEXT, "freopen");
    // Executing legit function
    result = (*libc_freopen)(pathname, mode, stream);
    fprintf(stderr, "%s freopen(\"%s\", \"%s\", %p) = %p\n",log_message, pathname, mode, stream, result);
    return result;
}
