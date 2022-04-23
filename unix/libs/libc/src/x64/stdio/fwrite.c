#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
size_t fwrite(const void * ptr, size_t size, size_t nmemb, FILE * stream) {
    // function prototype
    size_t (*libc_fwrite)(const void * ptr, size_t size, size_t nmemb, FILE * stream);
    // function return value
    size_t result = 0;
    // resolving function from actual libc
    libc_fwrite = dlsym(RTLD_NEXT, "fwrite");
    // Executing legit function
    result = (*libc_fwrite)(ptr, size, nmemb, stream);
    fprintf(stderr, "%s fwrite(%p, %zu, %zu, %p) = %zu\n",log_message, ptr, size, nmemb, stream, result);
    return result;
}
