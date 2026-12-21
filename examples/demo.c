#include "sample.h"

#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

enum { THREADS = 4, ITERATIONS = 50 };

static void *worker(void *argument)
{
    (void)argument;
    for (int index = 0; index < ITERATIONS; index++) {
        unsigned char byte = 0;
        errno = EDOM;
        if (sample_shift(&byte, 1, 1) != 0 || errno != EDOM || byte != 1) {
            return "forwarding failed";
        }
    }
    return NULL;
}

static int concurrent_demo(void)
{
    pthread_t workers[THREADS];
    for (int index = 0; index < THREADS; index++) {
        if (pthread_create(&workers[index], NULL, worker, NULL) != 0) {
            return 1;
        }
    }
    for (int index = 0; index < THREADS; index++) {
        void *result;
        if (pthread_join(workers[index], &result) != 0 || result != NULL) {
            return 1;
        }
    }
    unsigned int calls = sample_calls();
    printf("threads forwarded %u calls\n", calls);
    return calls == THREADS * ITERATIONS ? 0 : 1;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--threads") == 0) {
        return concurrent_demo();
    }
    if (argc == 2 && strcmp(argv[1], "--buffer") == 0) {
        unsigned char large[65] = {0};
        return sample_shift(large, sizeof(large), 1) != 0 || large[64] != 1;
    }

    unsigned char message[] = "abc";
    errno = EDOM;
    if (sample_shift(message, 3, 1) != 0 || errno != EDOM) {
        return 1;
    }
    if (sample_shift(NULL, 1, -2) != -1 || errno != EINVAL) {
        return 1;
    }
    if (sample_identity(message) != message || sample_identity(NULL) != NULL) {
        return 1;
    }
    double scaled = sample_scale(1.25, true);
    unsigned int calls = sample_calls();
    printf("%s scaled=%.2f successful_calls=%u\n", message, scaled, calls);
    sample_reset();
    return strcmp((char *)message, "bcd") != 0 || scaled != 2.5 ||
           calls != 1 || sample_calls() != 0;
}
