import sys

def read_stat(filename):
    f = open(filename)
    lines = f.readlines()
    f.close()
    for line in lines:
        line = line.rstrip()
        number, result, time = line.split()
        if result != 'success':
            continue
        number = int(number)
        time = float(time) * 1000
        yield [number, time]

def write_html(stat):
    print '<!DOCTYPE html>\n<html>\n<head>'
    print '<title>Buildbot build time statistics</title>'
    print '<script src="jquery.js"></script>'
    print '<script src="jquery.flot.js"></script>'
    print '</head>\n<body>'
    print '<div id="plot" style="width: 600px; height: 300px;"></div>'
    print '<script>'
    print 'var build = %s;' % list(stat)
    print 'var data = [{data: build}];'
    print 'var options = {yaxis: {mode: "time", timeformat: "%H:%M"}};'
    print '$.plot($("#plot"), data, options);'
    print '</script>'
    print '</body>\n</html>'

args = sys.argv[1:]
if len(args) != 1:
    print 'Usage: html_builds.py stat'
    sys.exit()

statfile = args[0]
stat = read_stat(statfile)
write_html(stat)
