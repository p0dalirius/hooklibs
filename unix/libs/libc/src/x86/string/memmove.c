#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void * memmove(void * dest, const void * src, size_t n) {
    // function prototype
    void * (*libc_memmove)(void * dest, const void * src, size_t n);
    // function return value
    void * result = 0;
    // resolving function from actual libc
    libc_memmove = dlsym(RTLD_NEXT, "memmove");
    // Executing legit function
    result = (*libc_memmove)(dest, src, n);
    fprintf(stderr, "%s memmove(%p, %p, %zu) = %p\n",log_message, dest, src, n, result);
    return result;
}
