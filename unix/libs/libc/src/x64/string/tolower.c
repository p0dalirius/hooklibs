#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
char * filter_bad_chars(char * s);

int tolower(int c) {
    // function prototype
    int (*libc_tolower)(int c);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_tolower = dlsym(RTLD_NEXT, "tolower");
    // Executing legit function
    result = (*libc_tolower)(c);
    fprintf(stderr, "%s tolower('%c') = '%c'\n",log_message, (char)c, (char)result);
    return result;
}
