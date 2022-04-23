#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : HookSourceGenerator.py
# Author             : Podalirius (@podalirius_)
# Date created       : 4 Aug 2021

import re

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
            for arg in args:
                # arg = arg.replace('const ',"")
                arg_name = arg.split(' ')[-1]
                arg_type = ' '.join(arg.split(' ')[:-1])
                data['args'].append({"type": arg_type, "name": arg_name})

        data['return_type'] = re.findall('(.*) %s\(.*\)' % data['name'], data['prototype'])[0]
        # print(json.dumps(data,indent=4))
        return data

    def generate(self, fprototype, includes, arch='x86'):
        f = self.get_function_infos(fprototype)

        if "..." in f['prototype']:
            print('      \x1b[91m[!] Ellipsis not implemented, in generating %s\x1b[0m' % fprototype)
            return None

        data = ""
        data += "\n".join(self.includes + includes) + "\n\n"
        data += "extern const char * log_message;\n"
        # data += "char * filter_bad_chars(char * s);\n\n"
        data += """%s {\n""" % f['prototype']
        data += """    // function prototype\n"""
        data += """    %s (*libc_%s)(%s);\n""" % (
            f['return_type'],
            f['name'],
            ", ".join([a["type"] + " " + a["name"] for a in f['args']]),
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
            debug_string = "%s(%s)" % (
                f["name"],
                ", ".join([
                    (
                        fmts_types[arch][a["type"].replace('const ', "")]
                        if a["type"].replace('const ', "") in fmts_types[arch].keys()
                        else "%p"
                    )
                    for a in f['args']
                ]
                )
            )

            debug_string += (
                " = " + fmts_types[arch][f["return_type"].replace('const ', "")]
                if f["return_type"].replace('const ', "") in fmts_types[arch].keys()
                else "%p"
            )

            data += """    fprintf(stderr, "%%s %s\\n",log_message,%s result);\n""" % (
                debug_string,
                " " + (
                    ", ".join([
                        # "filter_bad_chars(%s)" % a["name"]
                        "%s" % a["name"]
                        if a["type"] == "char *" else a["name"]
                        for a in f['args']
                    ]) + ","
                    if len(f['args']) != 0 else ""
                )
            )
        else:
            debug_string = "%s(%s)" % (
                f["name"],
                ", ".join([
                    (
                        fmts_types[arch][a["type"].replace('const ', "")]
                        if a["type"].replace('const ', "") in fmts_types[arch].keys()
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
        return (f, data)

