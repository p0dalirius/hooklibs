#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void setbuf(FILE * stream, char * buf) {
    // function prototype
    void (*libc_setbuf)(FILE * stream, char * buf);
    // function return value
    // resolving function from actual libc
    libc_setbuf = dlsym(RTLD_NEXT, "setbuf");
    // Executing legit function
    (*libc_setbuf)(stream, buf);
    fprintf(stderr, "%s setbuf(%p, \"%s\")\n",log_message,stream, buf);
}
