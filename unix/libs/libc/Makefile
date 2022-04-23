.PHONY: all compile test clean

CC := gcc
CCFLAGS := -Wall -fPIC -shared 
SRC_MAINFILE := src/hook_libc.c
SRC_x86_FUNCTIONS := src/x86/*/*.c
SRC_x64_FUNCTIONS := src/x64/*/*.c

all : clean compile

compile :
	@echo "======================[COMPILING]======================"
	@if [ ! -d ./bin/ ]; then mkdir ./bin/; fi
	$(CC) $(CCFLAGS) $(SRC_MAINFILE) $(SRC_x64_FUNCTIONS) -o bin/hook_libc.x64.so -ldl
	$(CC) -m32 $(CCFLAGS) $(SRC_MAINFILE) $(SRC_x86_FUNCTIONS) -o bin/hook_libc.x86.so -ldl

clean :
	@if [ -f "bin/hook_libc.x86.so" ]; then rm "bin/hook_libc.x86.so"; fi
	@if [ -f "bin/hook_libc.x64.so" ]; then rm "bin/hook_libc.x64.so"; fi
