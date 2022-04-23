#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fputs(const char * s, FILE * stream) {
    // function prototype
    int (*libc_fputs)(const char * s, FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fputs = dlsym(RTLD_NEXT, "fputs");
    // Executing legit function
    result = (*libc_fputs)(s, stream);
    fprintf(stderr, "%s fputs(\"%s\", %p) = %d\n",log_message, s, stream, result);
    return result;
}
