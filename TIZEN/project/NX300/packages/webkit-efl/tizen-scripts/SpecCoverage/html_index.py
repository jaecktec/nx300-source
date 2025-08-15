import sys
import csv
import contextlib

all_config = {
    'js': {
        'title': 'JavaScript',
        'tag': 'Script',
        'data': 'Line',
    },
    'css': {
        'title': 'CSS',
        'tag': 'Style',
        'data': 'Value',
    },
}

def read_index(filename):
    index = {}
    with open(filename) as f:
        mode = f.readline().strip()
        reader = csv.reader(f)
        for dirname, html, i, prop, data in reader:
            if prop == 'PARSEFAIL':
                continue
            if prop not in index:
                index[prop] = []
            index[prop].append((dirname, html, i, data))
    return mode, index

def to_info(datalist):
    dataset = set(datalist)
    if all(data.isdigit() for data in datalist):
        datalist = sorted(dataset, key=int)
    else:
        datalist = sorted(dataset)
    return ', '.join(datalist)

def write_html(head, props):
    print '<!DOCTYPE html>\n<html>\n<head>'
    print '<title>LayoutTests %s index: %s</title>' % (config['title'], head)
    print '</head>\n<body>'
    print '<p>'
    for prop in props:
        print '<a href="#%s">%s</a>' % (prop, prop)
    print '</p>'
    for prop in props:
        print '<p>'
        print '<a name="%s">' % (prop,)
        print '<h1>%s</h1>' % (prop,)
        last_position = None
        datalist = []
        for dirname, html, i, data in index[prop]:
            position = dirname, html, i
            if position != last_position:
                if datalist:
                    dirname, html, i = last_position
                    info = to_info(datalist)
                    print '%s %s %s %s %s %s<br>' % (
                        dirname, html, config['tag'], i, config['data'], info)
                last_position = position
                datalist = []
            datalist.append(data)
        dirname, html, i = last_position
        info = to_info(datalist)
        print '%s %s %s %s %s %s<br>' % (
            dirname, html, config['tag'], i, config['data'], info)
        print '</p>'
    print '</body>\n</html>'

def write_index_html(heads):
    print '<!DOCTYPE html>\n<html>\n<head>'
    print '<title>LayoutTests %s index</title>' % (config['title'],)
    print '</head>\n<body>'
    print '<p>'
    for head in heads:
        print '<a href="%s-%s.html">%s</a>' % (mode, head, head)
    print '</p>'
    print '</body>\n</html>'

args = sys.argv[1:]
if len(args) != 1:
    print 'Usage: html_index.py index'
    sys.exit()

indexfile = args[0]
mode, index = read_index(indexfile)

for prop in index:
    index[prop].sort()
props = sorted(index)

config = all_config[mode]

@contextlib.contextmanager
def output_to(filename):
    with open(filename, 'w') as f:
        old_stdout = sys.stdout
        sys.stdout = f
        yield
        sys.stdout = old_stdout

def get_head(prop):
    for prefix in ['-khtml-', '-moz-', 'mso-', '-webkit-']:
        if prop.startswith(prefix):
            prop = prop[len(prefix):]
    return prop[0].upper()
heads = sorted(set(get_head(prop) for prop in props))

for head in heads:
    head_props = [prop for prop in props if get_head(prop) == head]
    headfile = '%s-%s.html' % (mode, head)
    with output_to(headfile):
        write_html(head, head_props)

modefile = '%s.html' % (mode,)
with output_to(modefile):
    write_index_html(heads)
