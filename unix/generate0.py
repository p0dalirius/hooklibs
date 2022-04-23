#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          :
# Author             :
# Date created       :
# Date last modified :
# Python Version     : 3.*

import os
import sys
import re
import json
import argparse

def writefile(file, data):
    f = open(file, "w")
    f.write(data)
    f.close()
    return data

fmts_types = {
    "x86" : {
        "FILE *"        : "%p",
        "long int"      : "%d",
        "long"          : "%ld",
        "int"           : "%d",
        "char *"        : "\\\"%s\\\"",
        "void *"        : "%p",
        "fpos_t *"      : "%p",
        "off_t"         : "%ld",
        "size_t"        : "%zu",
        "wchar_t"       : "%ld",
        "wint_t"        : "%d",
        "unsigned int"  : "%d",
        "double"        : "%f",
        "long double"   : "%Lf",
        "long long int" : "%lld",
        "long unsigned int" : "%ld",
        "unsigned long" : "%ld",
        "pid_t"         : "%d"
    },
    "x64" : {
        "FILE *"        : "%p",
        "long int"      : "%ld",
        "long"          : "%ld",
        "int"           : "%d",
        "char *"        : "\\\"%s\\\"",
        "size_t"        : "%ld",
        "void *"        : "%p",
        "fpos_t *"      : "%p",
        "off_t"         : "%td",
        "size_t"        : "%zu",
        "wchar_t"       : "%d",
        "wint_t"        : "%d",
        "unsigned int"  : "%d",
        "double"        : "%f",
        "long double"   : "%Lf",
        "long long int" : "%lld",
        "long unsigned int" : "%ld",
        "unsigned long" : "%ld",
        "pid_t"         : "%d"
    }
}

class HookSourceGenerator(object):
    """docstring for HookSourceGenerator."""

    def __init__(self):
        super(HookSourceGenerator, self).__init__()
        self.includes = [
            "#define _GNU_SOURCE",
            "",
            "#include <stdio.h>",
            "#include <dlfcn.h>",
            "#include <sys/types.h>",
            "#include <stdarg.h>",
            "#include <wchar.h>"
        ]

    def get_function_infos(self, fprototype):
        data = {}
        data['prototype'] = re.sub("  +", " ", re.sub("\*", " * ", fprototype)).strip()
        data['name'] = re.findall('.* (.*)\(.*\)', data['prototype'])[0]
        # Parsing args
        args = re.findall('%s\((.*)\)' % data['name'], fprototype)[0]
        data['args'] = []
        if args != "void":
            args = [re.sub("  +", " ", re.sub("\*", " * ", arg)).strip() for arg in args.split(',')]
            for arg in args :
                # arg = arg.replace('const ',"")
                arg_name = arg.split(' ')[-1]
                arg_type = ' '.join(arg.split(' ')[:-1])
                data['args'].append({"type":arg_type, "name":arg_name})

        data['return_type'] = re.findall('(.*) %s\(.*\)' % data['name'], data['prototype'])[0]
        # print(json.dumps(data,indent=4))
        return data

    def generate(self, fprototype, includes, arch='x86'):
        f = self.get_function_infos(fprototype)

        if "..." in f['prototype']:
            print('      \x1b[91m[!] Ellipsis not implemented, in generating %s\x1b[0m' % fprototype)
            return None

        data = ""
        data += "\n".join(self.includes+includes)+"\n\n"
        data += "extern const char * log_message;\n"
        data += "char * filter_bad_chars(char * s);\n\n"
        data += """%s {\n""" % f['prototype']
        data += """    // function prototype\n"""
        data += """    %s (*libc_%s)(%s);\n""" % (
            f['return_type'],
            f['name'],
            ", ".join([a["type"]+" "+a["name"] for a in f['args']]),
        )
        data += """    // function return value\n"""

        # Defining a variable to store the result
        if f['return_type'] != "void":
            data += """    %s result = 0;\n""" % f['return_type']
        data += """    // resolving function from actual libc\n"""
        data += """    libc_%s = dlsym(RTLD_NEXT, "%s");\n""" % (f['name'], f['name'])

        # Executing legit function
        data += """    // Executing legit function\n"""
        if f['return_type'] != "void":
            data += """    result = (*libc_%s)(%s);\n""" % (
                f['name'],
                ", ".join([a["name"] for a in f['args']])
            )
        else:
            data += """    (*libc_%s)(%s);\n""" % (
                f['name'],
                ", ".join([a["name"] for a in f['args']])
            )

        #
        # If function type is not void :
        if f['return_type'] != "void":
            debug_string  = "%s(%s)" % (
                f["name"],
                ", ".join([
                        (
                            fmts_types[arch][a["type"].replace('const ',"")]
                            if a["type"].replace('const ',"") in fmts_types[arch].keys()
                            else "%p"
                        )
                        for a in f['args']
                    ]
                )
            )

            debug_string += (
                " = " + fmts_types[arch][f["return_type"].replace('const ',"")]
                if f["return_type"].replace('const ',"") in fmts_types[arch].keys()
                else "%p"
            )

            data += """    fprintf(stderr, "%%s %s\\n",log_message,%s result);\n""" % (
                debug_string,
                " " + (
                    ", ".join([
                        "filter_bad_chars(%s)" % a["name"]
                        # "%s" % a["name"]
                        if a["type"] == "char *" else a["name"]
                        for a in f['args']
                    ])+","
                    if len(f['args']) != 0 else ""
                )
            )
        else:
            debug_string  = "%s(%s)" % (
                f["name"],
                ", ".join([
                        (
                            fmts_types[arch][a["type"].replace('const ',"")]
                            if a["type"].replace('const ',"") in fmts_types[arch].keys()
                            else "%p"
                        )
                        for a in f['args']
                    ]
                )
            )

            data += """    fprintf(stderr, "%%s %s\\n",log_message,%s);\n""" % (
                debug_string,
                ", ".join([a["name"] for a in f['args']])
            )

        # If function type is not void :
        if f['return_type'] != "void":
            data += """    return result;\n"""
        #
        data += """}\n"""

        # print(data)
        return (f,data)

def gen_makefile(lib_infos):
    content  = ".PHONY: all compile test clean\n\n"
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

def gen_source_main(lib_infos):
    content  = "#define _GNU_SOURCE\n\n"
    content += "#include <stdio.h>\n"
    content += "#include <dlfcn.h>\n"
    content += "#include <sys/types.h>\n"
    content += "#include <stdarg.h>\n"
    content += "#include <string.h>\n"
    content += "#include <stdio.h>\n"
    content += "#include <stdlib.h>\n\n"
    content += "#define DEBUG_FILE \"trace.log\"\n\n"
    content += "const char * log_message = \"\\x1b[92m[DEBUG]\\x1b[0m\";\n\n"
    content += "char * filter_bad_chars(char * s) {\n"
    content += "\tunsigned int index = 0;\n"
    content += "\tunsigned int size  = 0;\n"
    content += "\tchar * final;\n"
    content += "\twhile (s[index] != 0) {\n"
    content += "\t\tif (s[index] > 0x1f && s[index] < 0x7f) { size += 1; }\n"
    content += "\t\telse if (s[index] == '\\n') { size += 2; }\n"
    content += "\t\telse if (s[index] == '\\t') { size += 2; }\n"
    content += "\t\telse if (s[index] == '\\r') { size += 2; }\n"
    content += "\t\telse { size += 4; }\n"
    content += "\t\tindex += 1;\n"
    content += "\t}\n"
    content += "\tfinal = malloc(size * sizeof(char));\n"
    content += "\tindex = 0;\n"
    content += "\twhile (s[index] != 0) {\n"
    content += "\t\tif (s[index] > 0x1f && s[index] < 0x7f) { sprintf(final, \"%s%c\", final, s[index]); }\n"
    content += "\t\telse if (s[index] == '\\n') { strcat(final, \"\\\\n\"); }\n"
    content += "\t\telse if (s[index] == '\\t') { strcat(final, \"\\\\t\"); }\n"
    content += "\t\telse if (s[index] == '\\r') { strcat(final, \"\\\\r\"); }\n"
    content += "\t\telse { sprintf(final, \"%s\\\\x%02x\", final, (unsigned char)s[index]); }\n"
    content += "\t\tindex += 1;\n"
    content += "\t}\n"
    content += "\treturn final;\n"
    content += "}\n\n"
    return content

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-t","--template", required=True, help="Template json file")
    parser.add_argument("-v","--verbose", required=False, action="store_true", help="Template json file")
    args = parser.parse_args()

    if os.path.exists(args.template) :
        f = open(args.template, "r")
        data = ''.join(f.readlines())
        f.close()
        lib_infos = json.loads(data)

        hs = HookSourceGenerator()
        for module in lib_infos["modules"]:
            print('[>] Generating hook functions for %s.h' % module)
            # Iterating archuitectures
            for arch in ['x86','x64'] :
                source_files_folder = "./libs/%s/src/%s/%s/" % (lib_infos["name"],arch,module)
                # Iterating on module's functions
                for fprototype in lib_infos["modules"][module]['functions']:
                    try:
                        # print(function,file=sys.stderr)
                        finfos, hook_c_source = hs.generate(fprototype, lib_infos["modules"][module]['includes'], arch=arch)
                        filename = source_files_folder + "%s.c" % finfos['name']
                        if args.verbose == True:
                            print('   [>] Generating %-15s ──> %s' % (finfos['name'], filename))
                        os.makedirs(source_files_folder, exist_ok=True)
                        f = open(filename, "w")
                        f.write(hook_c_source)
                        f.close()
                    except Exception as e:
                        print('     ', e)
                        print('      \x1b[91m[!] Error in generating %s\x1b[0m' % fprototype)

        ## Generating Makefile
        makefile_path = "./libs/%s/Makefile" % (lib_infos["name"])
        f = open(makefile_path, "w")
        f.write(gen_makefile(lib_infos))
        f.close()

        ## Generating entrypoint c source
        makefile_path = "./libs/%s/src/hook_%s.c" % (lib_infos["name"], lib_infos["name"])
        f = open(makefile_path, "w")
        f.write(gen_source_main(lib_infos))
        f.close()

    else:
        print('\x1b[91m[!] File %s not found or not readable\x1b[0m' % args.template)
