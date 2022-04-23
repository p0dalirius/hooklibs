#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void * memset(void * s, int c, size_t n) {
    // function prototype
    void * (*libc_memset)(void * s, int c, size_t n);
    // function return value
    void * result = 0;
    // resolving function from actual libc
    libc_memset = dlsym(RTLD_NEXT, "memset");
    // Executing legit function
    result = (*libc_memset)(s, c, n);
    fprintf(stderr, "%s memset(%p, %d, %zu) = %p\n",log_message, s, c, n, result);
    return result;
}
