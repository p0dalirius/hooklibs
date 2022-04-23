#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
FILE * tmpfile(void) {
    // function prototype
    FILE * (*libc_tmpfile)();
    // function return value
    FILE * result = 0;
    // resolving function from actual libc
    libc_tmpfile = dlsym(RTLD_NEXT, "tmpfile");
    // Executing legit function
    result = (*libc_tmpfile)();
    fprintf(stderr, "%s tmpfile() = %p\n",log_message,  result);
    return result;
}
