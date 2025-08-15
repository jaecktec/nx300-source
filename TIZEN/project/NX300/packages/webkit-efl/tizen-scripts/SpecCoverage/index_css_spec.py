import sys
import concurrent.futures
import csv
import lxml.html

def read_urls(filename):
    f = open(filename)
    lines = f.readlines()
    f.close()
    category = ''
    for line in lines:
        line = line.rstrip()
        if not line:
            continue
        if not line.startswith('http://'):
            category = line
            continue
        url = line
        yield category, url

def text_value(element):
    text = element.text_content()
    text = text.strip()
    # Smart quotes
    text = text.replace(u'\u2018', "'")
    text = text.replace(u'\u2019', "'")
    # Non-breaking space
    text = text.replace(u'\u00a0', ' ')
    return ' '.join(text.split())

def props_of_url(url):
    tree = lxml.html.parse(url)
    root = tree.getroot()
    tables = root.cssselect('table.proptable')
    assert len(tables) == 1
    table = tables[0]
    headers = [text_value(cell) for cell in table.cssselect('thead th')]
    for row in table.cssselect('tbody tr'):
        prop = ''
        values = ''
        for header, cell in zip(headers, row.cssselect('th, td')):
            if header == 'Property':
                prop = text_value(cell)
            elif header == 'Values':
                values = text_value(cell)
        if ',' not in prop:
            yield prop, values
        else:
            props = prop.split(', ')
            for prop in props:
                prop = prop.strip()
                yield prop, values

def process((category, url)):
    result = []
    for prop, values in props_of_url(url):
        data = [category, url, prop, values]
        result.append(data)
    return url, result

def main(urlsfile):
    sys.stdout.write('css\r\n')
    writer = csv.writer(sys.stdout)
    with concurrent.futures.ProcessPoolExecutor() as executor:
        for url, result in executor.map(process, read_urls(urlsfile)):
            print >>sys.stderr, url
            writer.writerows(result)

if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) != 1:
        print 'Usage: index_css_spec.py URLs'
        sys.exit()
    urlsfile = args[0]
    main(urlsfile)
