#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void clearerr(FILE * stream) {
    // function prototype
    void (*libc_clearerr)(FILE * stream);
    // function return value
    // resolving function from actual libc
    libc_clearerr = dlsym(RTLD_NEXT, "clearerr");
    // Executing legit function
    (*libc_clearerr)(stream);
    fprintf(stderr, "%s clearerr(%p)\n",log_message,stream);
}
