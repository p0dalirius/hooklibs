#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
void perror(const char * s) {
    // function prototype
    void (*libc_perror)(const char * s);
    // function return value
    // resolving function from actual libc
    libc_perror = dlsym(RTLD_NEXT, "perror");
    // Executing legit function
    (*libc_perror)(s);
    fprintf(stderr, "%s perror(\"%s\")\n",log_message,s);
}
