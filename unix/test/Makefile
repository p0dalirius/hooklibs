.PHONY: all compile test clean

CC := gcc
CCFLAGS := -Wall

all : clean compile

compile :
	@echo "======================[COMPILING]======================"
	@if [ ! -d ./bin/ ]; then mkdir -p ./bin/; fi
	$(CC) $(CCFLAGS) src/test.c -o bin/test.elf64
	$(CC) -m32 $(CCFLAGS) src/test.c -o bin/test.elf32

test :
	@echo "========================[TESTS]========================"
	$(CC) -Wall -g -fno-builtin $(TESTSRC) -o $(TESTPROG)
	# export LD_LIBRARY_PATH=$(shell pwd)
	LD_PRELOAD=./bin/hooklibc.x64.so $(TESTPROG)

clean :
	@if [ -f "bin/hooklibc.x64.so" ]; then rm "bin/hooklibc.x64.so"; fi
	@if [ -f "bin/hooklibc.x86.so" ]; then rm "bin/hooklibc.x86.so"; fi
	@if [ -f $(TESTPROG) ]; then rm $(TESTPROG); fi
