#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int printf(const char * restrict format, ...) {
    char fmlt_string[500]; //bof
    // function prototype
    puts("test");
    int (*libc_printf)(const char * restrict format, va_list argp);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_printf = dlsym(RTLD_NEXT, "printf");
    // Executing legit function3
    va_list args;
    va_start(args, format);
    result = (*libc_printf)(format, args);
    //
    //
    // vprintf( format, args );
    // puts("HERE\n");

    // fprintf(stderr, "[+] printf(\"%s\", ...) = %d\n", format, result);
    puts("sprintf : ");
    sprintf(fmlt_string, "[+] printf(\"%s\")\n", format);
    puts("vfprintf : ");
    vfprintf(stderr, fmlt_string, args);
    va_end(args);
    return result;
}

// M4keToday at 11:12 AM
// __VA_ARGS__
// SkrixToday at 11:14 AM
// vprintf( format, arglist );

int strcmp(const char * s1, const char * s2) {
    // function prototype
    int (*libc_strcmp)(const char * s1, const char * s2);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_strcmp = dlsym(RTLD_NEXT, "strcmp");
    // Executing legit function
    result = (*libc_strcmp)(s1, s2);
    fprintf(stderr, "[+] strcmp(...) = %d\n", result);
    return result;
}

// https://stackoverflow.com/questions/150543/forward-an-invocation-of-a-variadic-function-in-c
