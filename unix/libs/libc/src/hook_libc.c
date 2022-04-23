#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define DEBUG_FILE "trace.log"

const char * log_message = "\x1b[92m[DEBUG]\x1b[0m";

char * filter_bad_chars(char * s) {
	unsigned int index = 0;
	unsigned int size  = 0;
	char * final;
	while (s[index] != 0) {
		if (s[index] > 0x1f && s[index] < 0x7f) { size += 1; }
		else if (s[index] == '\n') { size += 2; }
		else if (s[index] == '\t') { size += 2; }
		else if (s[index] == '\r') { size += 2; }
		else { size += 4; }
		index += 1;
	}
	final = malloc(size * sizeof(char));
	index = 0;
	while (s[index] != 0) {
		if (s[index] > 0x1f && s[index] < 0x7f) { sprintf(final, "%s%c", final, s[index]); }
		else if (s[index] == '\n') { strcat(final, "\\n"); }
		else if (s[index] == '\t') { strcat(final, "\\t"); }
		else if (s[index] == '\r') { strcat(final, "\\r"); }
		else { sprintf(final, "%s\\x%02x", final, (unsigned char)s[index]); }
		index += 1;
	}
	return final;
}

