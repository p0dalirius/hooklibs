.PHONY: all compile test clean

CC := gcc
CCFLAGS := -Wall -fPIC -shared
SRC_MAINFILE := libc.c

all : clean compile test

compile :
	@echo "======================[COMPILING]======================"
	@if [ ! -d ./bin/ ]; then mkdir ./bin/; fi
	$(CC) $(CCFLAGS) $(SRC_MAINFILE) -o bin/hook_libc.x64.so -ldl
	$(CC) -m32 $(CCFLAGS) $(SRC_MAINFILE) -o bin/hook_libc.x86.so -ldl

clean :
	@if [ -f "bin/hook_libc.x86.so" ]; then rm "bin/hook_libc.x86.so"; fi
	@if [ -f "bin/hook_libc.x64.so" ]; then rm "bin/hook_libc.x64.so"; fi

test:
	gcc -Wall -fno-builtin main.c -o main
	LD_PRELOAD=./bin/hook_libc.x64.so ./main
