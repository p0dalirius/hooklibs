#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : x64.py
# Author             : Podalirius (@podalirius_)
# Date created       : 4 Aug 2021


class FormatString_X64(object):
    """
    Documentation for class FormatString_X64
    """

    def __init__(self):
        super(FormatString_X64, self).__init__()
        self.data = {
            "FILE *": "%p",
            "long int": "%ld",
            "long": "%ld",
            "int": "%d",
            "char *": "\\\"%s\\\"",
            # "size_t": "%ld",
            "void *": "%p",
            "fpos_t *": "%p",
            "off_t": "%td",
            "size_t": "%zu",
            "wchar_t": "%d",
            "wint_t": "%d",
            "unsigned int": "%d",
            "double": "%f",
            "long double": "%Lf",
            "long long int": "%lld",
            "long unsigned int": "%ld",
            "unsigned long": "%ld",
            "pid_t": "%d"
        }



