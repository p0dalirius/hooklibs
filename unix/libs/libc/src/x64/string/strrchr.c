#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * strrchr(const char * s, int c) {
    // function prototype
    char * (*libc_strrchr)(const char * s, int c);
    // function return value
    char * result = 0;
    // resolving function from actual libc
    libc_strrchr = dlsym(RTLD_NEXT, "strrchr");
    // Executing legit function
    result = (*libc_strrchr)(s, c);
    fprintf(stderr, "%s strrchr(\"%s\", %d) = \"%s\"\n",log_message, s, c, result);
    return result;
}
