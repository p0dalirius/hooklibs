#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : MakefileGenerator.py
# Author             : Podalirius (@podalirius_)
# Date created       : 4 Aug 2021

class MakefileGenerator(object):
    """
    Documentation for class MakefileGenerator
    """

    def __init__(self):
        super(MakefileGenerator, self).__init__()
        
    def export(self):
        pass


def gen_makefile(lib_infos):
    content = ".PHONY: all compile test clean\n\n"
    #
    content += "CC := gcc\nCCFLAGS := -Wall -fPIC -shared %s\n" % lib_infos["compilation"]["flags"]
    content += "SRC_MAINFILE := src/hook_%s.c\nSRC_x86_FUNCTIONS := src/x86/*/*.c\nSRC_x64_FUNCTIONS := src/x64/*/*.c\n\n" % lib_infos['name']
    #
    content += "all : clean compile\n\n"
    #
    content += "compile :\n"
    content += "\t@echo \"======================[COMPILING]======================\"\n"
    content += "\t@if [ ! -d ./bin/ ]; then mkdir ./bin/; fi\n"
    content += "\t$(CC) $(CCFLAGS) $(SRC_MAINFILE) $(SRC_x64_FUNCTIONS) -o bin/hook_%s.x64.so -ldl\n" % (lib_infos['name'])
    content += "\t$(CC) -m32 $(CCFLAGS) $(SRC_MAINFILE) $(SRC_x86_FUNCTIONS) -o bin/hook_%s.x86.so -ldl\n\n" % (lib_infos['name'])
    #
    content += "clean :\n"
    content += "\t@if [ -f \"bin/hook_%s.x86.so\" ]; then rm \"bin/hook_%s.x86.so\"; fi\n" % (lib_infos['name'], lib_infos['name'])
    content += "\t@if [ -f \"bin/hook_%s.x64.so\" ]; then rm \"bin/hook_%s.x64.so\"; fi\n" % (lib_infos['name'], lib_infos['name'])

    return content