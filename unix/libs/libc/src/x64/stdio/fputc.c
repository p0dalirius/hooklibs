#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fputc(int c, FILE * stream) {
    // function prototype
    int (*libc_fputc)(int c, FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fputc = dlsym(RTLD_NEXT, "fputc");
    // Executing legit function
    result = (*libc_fputc)(c, stream);
    fprintf(stderr, "%s fputc(%d, %p) = %d\n",log_message, c, stream, result);
    return result;
}
