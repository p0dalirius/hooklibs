#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void rewind(FILE * stream) {
    // function prototype
    void (*libc_rewind)(FILE * stream);
    // function return value
    // resolving function from actual libc
    libc_rewind = dlsym(RTLD_NEXT, "rewind");
    // Executing legit function
    (*libc_rewind)(stream);
    fprintf(stderr, "%s rewind(%p)\n",log_message,stream);
}
