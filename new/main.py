#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# File name          : main.py
# Author             : Podalirius (@podalirius_)
# Date created       : 4 Aug 2021

import argparse
from lib import *



def parseargs():
    parser = argparse.ArgumentParser(description="Description message")
    parser.add_argument("-a", "--arch", default=None, help="target architectures")
    return parser.parse_args()


if __name__ == '__main__':
    options = parseargs()

