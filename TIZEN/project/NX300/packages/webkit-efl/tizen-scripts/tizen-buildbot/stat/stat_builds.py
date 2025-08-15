import sys
import os
import pickle

from buildbot.status.builder import Results

def buildfiles(builddir):
    result = []
    for filename in os.listdir(builddir):
        if not filename.isdigit():
            continue
        number = int(filename)
        buildfile = os.path.join(builddir, filename)
        result.append((number, buildfile))
    result.sort()
    result = result[-100:]
    result = [buildfile for number, buildfile in result]
    return result

def main(builddir):
    for buildfile in buildfiles(builddir):
        f = open(buildfile)
        build = pickle.load(f)
        f.close()
        elapsed = build.finished - build.started
        print build.number, Results[build.results], elapsed

args = sys.argv[1:]
if len(args) != 1:
    print 'Usage: stat_builds.py builddir'
    sys.exit()

builddir = args[0]
main(builddir)
