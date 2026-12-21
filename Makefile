PYTHON ?= python3
CC ?= cc
CFLAGS ?= -O2
STRICT_CFLAGS := -std=gnu11 -Wall -Wextra -Wformat=2 -Wstrict-prototypes -Werror
BUILD := build
BACKEND_DIR := $(BUILD)/backend
PROXY_DIR := $(BUILD)/proxy
SONAME := libsample.so.1
BACKEND := $(BACKEND_DIR)/$(SONAME)
PROXY := $(PROXY_DIR)/$(SONAME)

.PHONY: all demo test clean
.DELETE_ON_ERROR:

all: $(BUILD)/demo $(PROXY)

$(BUILD) $(BACKEND_DIR) $(PROXY_DIR):
	mkdir -p "$@"

$(BACKEND): examples/sample.c examples/sample.h | $(BACKEND_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT_CFLAGS) $(LDFLAGS) -fPIC -shared \
		-Wl,-soname,$(SONAME) $< -o "$@"

$(BUILD)/proxy.c: hooklibs.py src/runtime.c examples/sample.json | $(BUILD)
	$(PYTHON) hooklibs.py --manifest examples/sample.json --backend "$(abspath $(BACKEND))" --output "$@"

$(PROXY): $(BUILD)/proxy.c examples/sample.h | $(PROXY_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT_CFLAGS) $(LDFLAGS) -Iexamples -fPIC -shared \
		-Wl,-z,defs,-soname,$(SONAME) $< -o "$@" -ldl -pthread

$(BUILD)/demo: examples/demo.c examples/sample.h $(BACKEND) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT_CFLAGS) $(LDFLAGS) $< -o "$@" -pthread \
		-L"$(BACKEND_DIR)" -l:$(SONAME) -Wl,-rpath,'$$ORIGIN/backend'

demo: all
	rm -f "$(BUILD)/trace.jsonl"
	LD_LIBRARY_PATH="$(abspath $(PROXY_DIR))" HOOKLIBS_TRACE="$(abspath $(BUILD)/trace.jsonl)" ./$(BUILD)/demo
	cat "$(BUILD)/trace.jsonl"

test: all
	CC="$(CC)" $(PYTHON) -m unittest discover -s tests -v

clean:
	rm -rf "$(BUILD)"
