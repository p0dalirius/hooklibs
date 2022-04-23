#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int ungetc(int c, FILE * stream) {
    // function prototype
    int (*libc_ungetc)(int c, FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_ungetc = dlsym(RTLD_NEXT, "ungetc");
    // Executing legit function
    result = (*libc_ungetc)(c, stream);
    fprintf(stderr, "%s ungetc(%d, %p) = %d\n",log_message, c, stream, result);
    return result;
}
