#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <link.h>
#include <locale.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>

struct hooklibs_backend {
    void *handle;
    struct link_map *map;
};

struct hooklibs_record {
    char *data;
    size_t length;
    size_t capacity;
    bool failed;
};

static void hooklibs_initialize(void);

static pthread_once_t hooklibs_once = PTHREAD_ONCE_INIT;
static _Thread_local bool hooklibs_initializing;
static _Thread_local bool hooklibs_tracing;
static atomic_uint_fast64_t hooklibs_sequence;
static int hooklibs_trace_fd = -1;

static _Noreturn void hooklibs_fail(const char *subject, const char *reason)
{
    sigset_t blocked;
    sigemptyset(&blocked);
    sigaddset(&blocked, SIGPIPE);
    sigaddset(&blocked, SIGXFSZ);
    pthread_sigmask(SIG_BLOCK, &blocked, NULL);
    dprintf(STDERR_FILENO, "hooklibs: %s: %s\n", subject, reason);
    _exit(127);
}

static struct hooklibs_backend hooklibs_open_backend(void)
{
    struct hooklibs_backend backend;
    backend.handle = dlopen(HOOKLIBS_BACKEND, RTLD_NOW | RTLD_LOCAL);
    if (!backend.handle) {
        hooklibs_fail(HOOKLIBS_BACKEND, dlerror());
    }
    if (dlinfo(backend.handle, RTLD_DI_LINKMAP, &backend.map) != 0) {
        hooklibs_fail(HOOKLIBS_BACKEND, dlerror());
    }

    void *proxy_map;
    Dl_info info;
    if (!dladdr1((void *)&hooklibs_initialize, &info, &proxy_map, RTLD_DL_LINKMAP)) {
        hooklibs_fail(HOOKLIBS_BACKEND, "cannot identify the proxy");
    }
    if (backend.map == proxy_map) {
        hooklibs_fail(HOOKLIBS_BACKEND, "backing library resolves to the proxy itself");
    }
    return backend;
}

static void *hooklibs_resolve(struct hooklibs_backend backend, const char *symbol)
{
    dlerror();
    void *address = dlsym(backend.handle, symbol);
    const char *error = dlerror();
    if (error) {
        hooklibs_fail(symbol, error);
    }

    void *owner;
    Dl_info info;
    if (!address || !dladdr1(address, &info, &owner, RTLD_DL_LINKMAP) || owner != backend.map) {
        hooklibs_fail(symbol, "symbol is not defined by the backing library");
    }
    return address;
}

static void hooklibs_open_trace(void)
{
    const char *path = secure_getenv("HOOKLIBS_TRACE");
    if (!path || !*path) {
        return;
    }
    int fd = (int)syscall(SYS_openat, AT_FDCWD, path,
                          O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC | O_NONBLOCK | O_NOFOLLOW, 0600);
    if (fd < 0) {
        return;
    }
    struct stat status;
    if (fstat(fd, &status) != 0 || !S_ISREG(status.st_mode)) {
        syscall(SYS_close, fd);
        return;
    }
    hooklibs_trace_fd = fd;
}

static void hooklibs_ready(void)
{
    if (hooklibs_initializing) {
        hooklibs_fail(HOOKLIBS_BACKEND, "recursive proxy call during backend initialization");
    }
    hooklibs_initializing = true;
    if (pthread_once(&hooklibs_once, hooklibs_initialize) != 0) {
        hooklibs_fail(HOOKLIBS_BACKEND, "proxy initialization failed");
    }
    hooklibs_initializing = false;
}

static uint_fast64_t hooklibs_next_call(void)
{
    if (hooklibs_trace_fd < 0 || hooklibs_tracing) {
        return 0;
    }
    return atomic_fetch_add_explicit(&hooklibs_sequence, 1, memory_order_relaxed) + 1;
}

static void hooklibs_append(struct hooklibs_record *record, const char *format, ...)
    __attribute__((format(printf, 2, 3)));

static void hooklibs_append(struct hooklibs_record *record, const char *format, ...)
{
    if (record->failed) {
        return;
    }
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    int length = vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);

    if (length < 0 || (size_t)length >= sizeof(text) ||
        (size_t)length > SIZE_MAX - record->length) {
        record->failed = true;
        return;
    }
    size_t required = record->length + (size_t)length;
    if (required > record->capacity) {
        size_t capacity = required <= SIZE_MAX / 2 ? required * 2 : required;
        char *data = realloc(record->data, capacity);
        if (!data) {
            record->failed = true;
            return;
        }
        record->data = data;
        record->capacity = capacity;
    }

    if (length) {
        memcpy(record->data + record->length, text, (size_t)length);
        record->length = required;
    }
}

static struct hooklibs_record hooklibs_begin(
    const char *function, const char *phase, uint_fast64_t call)
{
    hooklibs_tracing = true;
    struct hooklibs_record record = {0};
    hooklibs_append(&record, "{\"pid\":%jd,\"proxy\":\"0x%" PRIxPTR
                   "\",\"call\":%" PRIuFAST64 ",\"function\":\"%s\",\"phase\":\"%s\"",
                   (intmax_t)getpid(), (uintptr_t)&hooklibs_sequence, call, function, phase);
    return record;
}

static void hooklibs_write_trace(const char *data, size_t length)
{
    sigset_t blocked;
    sigset_t previous;
    sigset_t pending;
    sigemptyset(&blocked);
    sigaddset(&blocked, SIGXFSZ);
    if (pthread_sigmask(SIG_BLOCK, &blocked, &previous) != 0) {
        return;
    }

    // Drop a file-size-limit signal from this write while preserving any
    // signal that was already pending for the application.
    if (sigpending(&pending) == 0) {
        long written;
        do {
            written = syscall(SYS_write, hooklibs_trace_fd, data, length);
        } while (written < 0 && errno == EINTR);
        if (written < 0 && errno == EFBIG && !sigismember(&pending, SIGXFSZ)) {
            const struct timespec no_wait = {0};
            while (sigtimedwait(&blocked, NULL, &no_wait) < 0 && errno == EINTR) {
            }
        }
    }
    pthread_sigmask(SIG_SETMASK, &previous, NULL);
}

static void hooklibs_emit(struct hooklibs_record *record)
{
    hooklibs_append(record, "}\n");
    if (!record->failed) {
        hooklibs_write_trace(record->data, record->length);
    }
    free(record->data);
    hooklibs_tracing = false;
}

static inline void hooklibs_signed(struct hooklibs_record *record, intmax_t value)
{
    hooklibs_append(record, "%jd", value);
}

static inline void hooklibs_unsigned(struct hooklibs_record *record, uintmax_t value)
{
    hooklibs_append(record, "%ju", value);
}

static inline void hooklibs_boolean(struct hooklibs_record *record, bool value)
{
    hooklibs_append(record, "%s", value ? "true" : "false");
}

static inline void hooklibs_float(struct hooklibs_record *record, long double value)
{
    // Use the C numeric locale to keep hexadecimal floating point stable.
    locale_t locale = newlocale(LC_NUMERIC_MASK, "C", (locale_t)0);
    if (!locale) {
        hooklibs_append(record, "null");
        return;
    }
    locale_t previous = uselocale(locale);
    if (previous) {
        hooklibs_append(record, "\"%La\"", value);
        uselocale(previous);
    } else {
        hooklibs_append(record, "null");
    }
    freelocale(locale);
}

static inline void hooklibs_pointer(struct hooklibs_record *record, const void *value)
{
    if (value) {
        hooklibs_append(record, "\"0x%" PRIxPTR "\"", (uintptr_t)value);
    } else {
        hooklibs_append(record, "null");
    }
}

static inline void hooklibs_buffer(
    struct hooklibs_record *record, const void *pointer, uintmax_t length)
{
    unsigned char bytes[64];
    size_t wanted = length > sizeof(bytes) ? sizeof(bytes) : (size_t)length;
    ssize_t received = 0;
    if (wanted && !pointer) {
        received = -1;
    } else if (wanted) {
        struct iovec local = { .iov_base = bytes, .iov_len = wanted };
        struct iovec remote = { .iov_base = (void *)pointer, .iov_len = wanted };
        received = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
    }

    hooklibs_append(record, "{\"address\":");
    hooklibs_pointer(record, pointer);
    hooklibs_append(record, ",\"size\":%ju,", length);
    if (received < 0 || (size_t)received != wanted) {
        hooklibs_append(record, "\"hex\":null,\"status\":\"unavailable\"}");
        return;
    }

    const char digits[] = "0123456789abcdef";
    char hex[2 * sizeof(bytes) + 1];
    for (size_t index = 0; index < wanted; index++) {
        hex[2 * index] = digits[bytes[index] >> 4];
        hex[2 * index + 1] = digits[bytes[index] & 15];
    }
    hex[2 * wanted] = '\0';
    hooklibs_append(record, "\"hex\":\"%s\",\"status\":\"%s\"}",
                   hex, length > wanted ? "truncated" : "ok");
}
