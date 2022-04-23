#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int fclose(FILE * stream) {
    // function prototype
    int (*libc_fclose)(FILE * stream);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_fclose = dlsym(RTLD_NEXT, "fclose");
    // Executing legit function
    result = (*libc_fclose)(stream);
    fprintf(stderr, "%s fclose(%p) = %d\n",log_message, stream, result);
    return result;
}
