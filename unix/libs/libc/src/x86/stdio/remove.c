#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int remove(const char * pathname) {
    // function prototype
    int (*libc_remove)(const char * pathname);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_remove = dlsym(RTLD_NEXT, "remove");
    // Executing legit function
    result = (*libc_remove)(pathname);
    fprintf(stderr, "%s remove(\"%s\") = %d\n",log_message, pathname, result);
    return result;
}
