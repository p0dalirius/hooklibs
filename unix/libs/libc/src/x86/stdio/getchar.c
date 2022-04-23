#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int getchar(void) {
    // function prototype
    int (*libc_getchar)();
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_getchar = dlsym(RTLD_NEXT, "getchar");
    // Executing legit function
    result = (*libc_getchar)();
    fprintf(stderr, "%s getchar() = %d\n",log_message,  result);
    return result;
}
