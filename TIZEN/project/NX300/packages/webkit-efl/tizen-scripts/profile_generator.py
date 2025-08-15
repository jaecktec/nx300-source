#! /usr/bin/python
# scripted by ryuan.choi
import sys
import os
import re

# gloaval variables.
fileMap = {}
macro = ""
CONFIG_HEADER = "include \"config.h\""
HEADER = """
#include "WebCore/platform/tizen/TizenProfiler.h"
"""

# functions
def resetFunctions(srcStr):
    srcStr = srcStr.replace(HEADER, "")
    srcStr = srcStr.replace(macro, "")
    return srcStr

def injectHeader(srcStr):
    return srcStr.replace(CONFIG_HEADER, CONFIG_HEADER + HEADER)

def injectFunctions(srcStr, functions):
    if "*" in functions:
        return re.sub(r"(\w*\([\s\w,&\*]*\)[\s\w]*\n{)", r"\1" + macro, srcStr)
    else:
        functions = "|".join(str(i).strip() for i in functions)
        return re.sub(r"((" + functions + ")\([\s\w,&\*]*\)[\s\w]*\n{)", r"\1" + macro, srcStr)

# main code
# check options
if "log" in sys.argv:
    macro = "TIZEN_LOG"
else:
    macro = "TIZEN_PROFILE"

fin = open("tizen-scripts/profile_generator.dat", "r")
lines = fin.readlines()
fin.close()
for line in lines:
    if line.startswith("#") or ":" not in line:
        continue

    items = line.strip().split(":")
    functionNames = set(items[1].split(','))
    fileName = items[0]
    if fileName in fileMap:
        fileMap[fileName] = fileMap[fileName] | functionNames
    else:
        fileMap[fileName] = functionNames

for fileName, functions in fileMap.iteritems():
    src = open("Source/" + fileName, "r")
    srcStr = src.read()
    src.close()

    buffer = resetFunctions(srcStr)
    if "reset" not in sys.argv:
        buffer = injectHeader(buffer)
        buffer = injectFunctions(buffer, functions)

    dest = open("Source/" + fileName, "w")
    dest.write(buffer)
    dest.close()
