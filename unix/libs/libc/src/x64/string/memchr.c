#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void * memchr(const void * s, int c, size_t n) {
    // function prototype
    void * (*libc_memchr)(const void * s, int c, size_t n);
    // function return value
    void * result = 0;
    // resolving function from actual libc
    libc_memchr = dlsym(RTLD_NEXT, "memchr");
    // Executing legit function
    result = (*libc_memchr)(s, c, n);
    fprintf(stderr, "%s memchr(%p, %d, %zu) = %p\n",log_message, s, c, n, result);
    return result;
}
