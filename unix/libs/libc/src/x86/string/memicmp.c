#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <wchar.h>

extern const char * log_message;
int memicmp(void * buf1, void * buf2, unsigned int cnt) {
    // function prototype
    int (*libc_memicmp)(void * buf1, void * buf2, unsigned int cnt);
    // function return value
    int result = 0;
    // resolving function from actual libc
    libc_memicmp = dlsym(RTLD_NEXT, "memicmp");
    // Executing legit function
    result = (*libc_memicmp)(buf1, buf2, cnt);
    fprintf(stderr, "%s memicmp(%p, %p, %d) = %d\n",log_message, buf1, buf2, cnt, result);
    return result;
}
