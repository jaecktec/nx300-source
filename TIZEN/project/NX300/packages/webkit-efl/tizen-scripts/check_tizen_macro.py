import os
import re
import sys
import commands

for line in open("Source/JavaScriptCore/wtf/Platform.h"):
    if "ENABLE_TIZEN" in line:
        part = line.split(" ")
        part[1].strip()
        if part[0] == "#define":
            search_string = "\(" + part[1].replace("ENABLE_", "") + "\)"
            result = 0

            output = commands.getoutput('grep -rl ' + search_string + ' Source/JavaScriptCore')
            if output != "":
                result = 1

            output = commands.getoutput('grep -rl ' + search_string + ' Source/WebCore')
            if output != "":
                result = 1
            output = commands.getoutput('grep -rl ' + search_string + ' Source/WebKit/efl')
            if output != "":
                result = 1

            output = commands.getoutput('grep -rl ' + search_string + ' Source/WebKit2')
            if output != "":
                result = 1

            if result == 0:
                print part[1]
