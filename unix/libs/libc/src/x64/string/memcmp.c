#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int memcmp(const void * s1, const void * s2, size_t n) {
    // function prototype
    int (*libc_memcmp)(const void * s1, const void * s2, size_t n);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_memcmp = dlsym(RTLD_NEXT, "memcmp");
    // Executing legit function
    result = (*libc_memcmp)(s1, s2, n);
    fprintf(stderr, "%s memcmp(%p, %p, %zu) = %d\n",log_message, s1, s2, n, result);
    return result;
}
