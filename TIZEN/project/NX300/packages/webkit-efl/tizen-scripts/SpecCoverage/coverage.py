import sys
import csv

all_config = {
    'js': {
        'title': 'JavaScript',
        'spec': 4,
        'webkit': 2,
    },
    'css': {
        'title': 'CSS',
        'spec': 2,
        'webkit': 0,
    },
}

all_status = {
    'present': {
        'title': 'Present',
        'short': 'present',
        'long': 'is implemented',
        'test': True,
    },
    'prefix-present': {
        'title': 'Present (prefix)',
        'short': 'present with prefix',
        'long': 'is implemented with prefix',
        'test': True,
    },
    'not-tested': {
        'title': 'Not Tested',
        'short': 'not tested',
        'long': 'is implemented but not tested',
        'test': False,
    },
    'prefix-not-tested': {
        'title': 'Not Tested (prefix)',
        'short': 'with prefix not tested',
        'long': 'is implemented with prefix but not tested',
        'test': False,
    },
    'not-implemented': {
        'title': 'Not Implemented',
        'short': 'not implemented',
        'long': 'is not implemented',
        'test': False,
    },
}

all_status_list = [
    'present',
    'prefix-present',
    'not-tested',
    'prefix-not-tested',
    'not-implemented',
]

def read_props(filename, filetype):
    index = {}
    with open(filename) as f:
        mode = f.readline().strip()
        config = all_config[mode]
        propindex = config[filetype]
        reader = csv.reader(f)
        for fields in reader:
            prop = fields[propindex]
            del fields[propindex]
            if prop not in index:
                index[prop] = []
            index[prop].append(fields)
    return mode, index

def read_test(filename):
    index = {}
    with open(filename) as f:
        reader = csv.reader(f)
        for prop, count in reader:
            index[prop] = int(count)
    return index

def id_of_url(url):
    _, dirname, filename = url.rsplit('/', 2)
    if filename.endswith('.html'):
        result = filename[:-len('.html')]
    else:
        result = dirname
    return result

def spec_link_js((category, url, heading_id, heading)):
    url_id = id_of_url(url)
    specs_url = 'js-specs.html#%s,%s,%s' % (category, url_id, heading_id)
    return '%s <a href="%s">%s</a> <a href="%s">%s</a><br>' % (
        category, url, url, specs_url, heading)

def spec_link_css((category, url, values)):
    return '%s <a href="%s">%s</a><br>' % (category, url, url)

args = sys.argv[1:]
if len(args) != 3:
    print 'Usage: coverage.py spec test webkit'
    sys.exit()

specfile, testfile, webkitfile = args
mode, spec = read_props(specfile, 'spec')
mode, webkit = read_props(webkitfile, 'webkit')
test = read_test(testfile)

config = all_config[mode]

if mode == 'js':
    spec_link = spec_link_js
elif mode == 'css':
    spec_link = spec_link_css

def prefix_prop(prop):
    return '-webkit-' + prop

def classify_prop(prop, test, webkit):
    prefixed_prop = prefix_prop(prop)
    tested = prop in test
    prefix_tested = prefixed_prop in test
    implemented = prop in webkit
    prefix_implemented = prefixed_prop in webkit
    if tested: return 'present'
    if prefix_tested: return 'prefix-present'
    if implemented: return 'not-tested'
    if prefix_implemented: return 'prefix-not-tested'
    return 'not-implemented'

def classify_props(spec, test, webkit):
    result = {}
    result['total'] = []
    for status in all_status_list:
        result[status] = []
    for prop in sorted(set(spec)):
        status = classify_prop(prop, test, webkit)
        result['total'].append(prop)
        result[status].append(prop)
    return result

def get_head(prop):
    for prefix in ['-khtml-', '-moz-', 'mso-', '-webkit-']:
        if prop.startswith(prefix):
            prop = prop[len(prefix):]
    return prop[0].upper()

classification = classify_props(spec, test, webkit)

print '<!DOCTYPE html>\n<html>\n<head>'
print '<title>%s test coverage</title>' % (config['title'],)
print '</head>\n<body>'

# Summary

print '<p>'
print '%d total,' % (len(classification['total']),)
for status in all_status_list:
    last = status == all_status_list[-1]
    punctuation = '.' if last else ','
    print '%d %s%s' % (len(classification[status]),
        all_status[status]['short'], punctuation)
print '</p>'
for status in all_status_list:
    print '<h1>%s</h1>' % (all_status[status]['title'],)
    print '<p>'
    for prop in classification[status]:
        print '<a href="#%s">%s</a>' % (prop, prop)
    print '</p>'

# Body

print '<h1>Detail</h1>'
for prop in classification['total']:
    print '<p>'
    print '<a name="%s">' % (prop,)
    print '%s, defined in<br>' % (prop,)
    for fields in spec[prop]:
        print spec_link(fields)
    status = classify_prop(prop, test, webkit)
    tested = all_status[status]['test']
    punctuation = '<br>' if tested else '.'
    print '%s%s' % (all_status[status]['long'], punctuation)
    if tested:
        if status == 'prefix-present':
            prop = prefix_prop(prop)
        head = get_head(prop)
        test_url = '%s-%s.html#%s' % (mode, head, prop)
        count = test[prop]
        if count == 1:
            print 'and has <a href="%s">%d test</a>.' % (test_url, count)
        else:
            print 'and has <a href="%s">%d tests</a>.' % (test_url, count)
    print '</p>'

print '</body>\n</html>'
