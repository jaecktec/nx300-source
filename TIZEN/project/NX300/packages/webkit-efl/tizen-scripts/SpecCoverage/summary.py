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
        'css': 'present',
        'test': True,
    },
    'prefix-present': {
        'title': 'Present (prefix)',
        'css': 'present',
        'test': True,
    },
    'not-tested': {
        'title': 'Not Tested',
        'css': 'not-tested',
        'test': False,
    },
    'prefix-not-tested': {
        'title': 'Not Tested (prefix)',
        'css': 'not-tested',
        'test': False,
    },
    'not-implemented': {
        'title': 'Not Implemented',
        'css': 'not-implemented',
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

def read_props_tree(filename, filetype):
    tree = []
    last_category = None
    last_url = None
    with open(filename) as f:
        mode = f.readline().strip()
        config = all_config[mode]
        propindex = config[filetype]
        reader = csv.reader(f)
        for fields in reader:
            category = fields[0]
            url = fields[1]
            prop = fields[propindex]
            if category != last_category:
                last_category = category
                tree_category = []
                category_props = []
                tree.append([category, tree_category, category_props])
            if url != last_url:
                last_url = url
                url_props = []
                tree_category.append([url, url_props])
            category_props.append(prop)
            url_props.append(prop)
    return mode, tree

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
    if result.startswith('css3-'):
        result = result[len('css3-'):]
    return result

args = sys.argv[1:]
if len(args) != 3:
    print 'Usage: summary.py spec test webkit'
    sys.exit()

specfile, testfile, webkitfile = args
mode, tree = read_props_tree(specfile, 'spec')
mode, webkit = read_props(webkitfile, 'webkit')
test = read_test(testfile)

config = all_config[mode]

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

for a in tree:
    a[-1] = classify_props(a[-1], test, webkit)
    for b in a[1]:
        b[-1] = classify_props(b[-1], test, webkit)

print '<!DOCTYPE html>\n<html>\n<head>'
print '<title>%s test coverage summary</title>' % (config['title'],)
print '<style>'
print '''
table { border-collapse: collapse; }
tbody { border-top: 1px solid black; }
th { vertical-align: baseline; text-align: left; }
th, td { padding: 0 5px; }
a { text-decoration: none; }
.present { color: green; }
.not-tested { color: red; }
.not-implemented { color: black; }
'''.strip()
print '</style>'
print '</head>\n<body>'

# Summary

def count_link(prefix, classification, status):
    count = len(classification[status])
    if not count:
        return '-'
    css = all_status[status]['css']
    return '<a href="#%s,%s" class="%s">%s</a>' % (prefix, status, css, count)

def write_counts(prefix, classification):
    print '<td><a href="#%s,total">%s</a></td>' % (
        prefix, len(classification['total']))
    print '<td>%s/%s</td>' % (
        count_link(prefix, classification, 'present'),
        count_link(prefix, classification, 'prefix-present'))
    print '<td>%s/%s</td>' % (
        count_link(prefix, classification, 'not-tested'),
        count_link(prefix, classification, 'prefix-not-tested'))
    print '<td>%s</td>' % (
        count_link(prefix, classification, 'not-implemented'))

print '<table>'
print '<thead>'
print '<tr>'
print '<th>Category</th>'
print '<th>Specification</th>'
print '<th>Total</th>'
print '<th>Present</th>'
print '<th>Not Tested</th>'
print '<th>Not Implemented</th>'
print '</tr>'
print '</thead>'
for category, tree_category, category_classification in tree:
    category_count = len(tree_category)
    print '<tbody>'
    print '<tr>'
    print '<th scope="rowgroup" rowspan="%s">%s</th>' % (
        category_count + 1, category)
    print '<td><a href="#%s">all</a></td>' % (category,)
    prefix = category
    write_counts(prefix, category_classification)
    print '</tr>'
    for url, url_classification in tree_category:
        url_id = id_of_url(url)
        print '<tr>'
        print '<th scope="row"><a href="#%s,%s">%s</a></th>' % (
            category, url_id, url_id)
        prefix = '%s,%s' % (category, url_id)
        write_counts(prefix, url_classification)
        print '</tr>'
    print '</tbody>'
print '</table>'

# Body

def write_links(prefix, classification, test):
    print '<p>'
    print '<a name="%s,total">' % (prefix,)
    print '<b>Total</b>:'
    for prop in classification['total']:
        url = '%s-coverage.html#%s' % (mode, prop)
        status = classify_prop(prop, test, webkit)
        css = all_status[status]['css']
        print '<a href="%s" class="%s">%s</a>' % (url, css, prop)
    print '</p>'
    for status in all_status_list:
        count = len(classification[status])
        if not count:
            continue
        css = all_status[status]['css']
        tested = all_status[status]['test']
        print '<p>'
        print '<a name="%s,%s">' % (prefix, status)
        print '<b>%s</b>:' % (all_status[status]['title'],)
        for prop in classification[status]:
            url = '%s-coverage.html#%s' % (mode, prop)
            if tested:
                if status == 'prefix-present':
                    count = test[prefix_prop(prop)]
                else:
                    count = test[prop]
                print '<a href="%s" class="%s">%s</a>(%s)' % (
                    url, css, prop, count)
            else:
                print '<a href="%s" class="%s">%s</a>' % (
                    url, css, prop)
        print '</p>'

print '<hr>'
for category, tree_category, category_classification in tree:
    print '<a name="%s">' % (category,)
    print '<h1>%s</h1>' % (category,)
    prefix = category
    write_links(prefix, category_classification, test)
    for url, url_classification in tree_category:
        url_id = id_of_url(url)
        print '<a name="%s,%s">' % (category, url_id)
        print '<h2><a href="%s">%s</a></h2>' % (url, url)
        prefix = '%s,%s' % (category, url_id)
        write_links(prefix, url_classification, test)

print '</body>\n</html>'
