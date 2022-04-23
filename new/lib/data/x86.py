#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : x86.py
# Author             : Podalirius (@podalirius_)
# Date created       : 4 Aug 2021


class FormatString_X86(object):
    """
    Documentation for class FormatString_X64
    """

    def __init__(self):
        super(FormatString_X86, self).__init__()
        self.data = {
            "FILE *": "%p",
            "long int": "%d",
            "long": "%ld",
            "int": "%d",
            "char *": "\\\"%s\\\"",
            "void *": "%p",
            "fpos_t *": "%p",
            "off_t": "%ld",
            "size_t": "%zu",
            "wchar_t": "%ld",
            "wint_t": "%d",
            "unsigned int": "%d",
            "double": "%f",
            "long double": "%Lf",
            "long long int": "%lld",
            "long unsigned int": "%ld",
            "unsigned long": "%ld",
            "pid_t": "%d"
        }