#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * fgets(char * s, int size, FILE * stream) {
    // function prototype
    char * (*libc_fgets)(char * s, int size, FILE * stream);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_fgets = dlsym(RTLD_NEXT, "fgets");
    // Executing legit function
    result = (*libc_fgets)(s, size, stream);
    fprintf(stderr, "%s fgets(\"%s\", %d, %p) = \"%s\"\n",log_message, s, size, stream, result);
    return result;
}
