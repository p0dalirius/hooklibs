#ifndef HOOKLIBS_SAMPLE_H
#define HOOKLIBS_SAMPLE_H

#include <stdbool.h>
#include <stddef.h>

int sample_shift(unsigned char *buffer, size_t length, int delta);
unsigned int sample_calls(void);
void sample_reset(void);
double sample_scale(double value, bool enabled);
void *sample_identity(void *pointer);

#endif
