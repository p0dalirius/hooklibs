#include "sample.h"

#include <errno.h>
#include <stdatomic.h>

static atomic_uint calls;

int sample_shift(unsigned char *buffer, size_t length, int delta)
{
    if (!buffer && length) {
        errno = EINVAL;
        return -1;
    }
    for (size_t index = 0; index < length; index++) {
        buffer[index] = (unsigned char)(buffer[index] + (unsigned char)delta);
    }
    atomic_fetch_add_explicit(&calls, 1, memory_order_relaxed);
    return 0;
}

unsigned int sample_calls(void)
{
    return atomic_load_explicit(&calls, memory_order_relaxed);
}

void sample_reset(void)
{
    atomic_store_explicit(&calls, 0, memory_order_relaxed);
}

double sample_scale(double value, bool enabled)
{
    return enabled ? value * 2 : value;
}

void *sample_identity(void *pointer)
{
    return pointer;
}
