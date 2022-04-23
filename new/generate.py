#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : generate.py
# Author             : Podalirius (@podalirius_)
# Date created       : 13 Nov 2021

import os
import sys
import re
import json
import argparse

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-t", "--template", required=True, help="Template json file")
    parser.add_argument("-v", "--verbose", required=False, action="store_true", help="Template json file")
    args = parser.parse_args()

    if os.path.exists(args.template):
        f = open(args.template, "r")
        data = ''.join(f.readlines())
        f.close()
        lib_infos = json.loads(data)

        hs = HookSourceGenerator()
        for module in lib_infos["modules"]:
            print('[>] Generating hook functions for %s.h' % module)
            # Iterating archuitectures
            for arch in ['x86', 'x64']:
                source_files_folder = "./libs/%s/src/%s/%s/" % (lib_infos["name"], arch, module)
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
