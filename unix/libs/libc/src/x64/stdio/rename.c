#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int rename(const char * oldpath, const char * newpath) {
    // function prototype
    int (*libc_rename)(const char * oldpath, const char * newpath);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_rename = dlsym(RTLD_NEXT, "rename");
    // Executing legit function
    result = (*libc_rename)(oldpath, newpath);
    fprintf(stderr, "%s rename(\"%s\", \"%s\") = %d\n",log_message, oldpath, newpath, result);
    return result;
}
