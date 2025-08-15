import sys
import os
import concurrent.futures
import csv
import html5lib
from html5lib import treewalkers
import cssutils
import logging

def htmls_of_path(root):
    for path, dirs, files in os.walk(root):
        # Omit platform-specific tests
        if 'platform' in dirs:
            dirs.remove('platform')
        dirs.sort()
        files.sort()
        dirname = path[len(root)+1:]
        htmls = []
        for name in files:
            if name.endswith('.html'):
                htmls.append(name)
        yield root, dirname, htmls

def get_attr(event, name):
    for attr, value in event['data']:
        if attr == name:
            return value
    return ''

def styles_of_html(html):
    with open(html) as f:
        tree = html5lib.parse(f, treebuilder='simpletree')
    walker = treewalkers.getTreeWalker('simpletree')
    in_style = False
    for event in walker(tree):
        etype = event['type']
        if etype == 'StartTag':
            name = event['name']
            if name == 'style':
                in_style = True
        elif etype == 'EndTag':
            name = event['name']
            if name == 'style':
                if in_style:
                    in_style = False
        elif in_style:
            if etype == 'Characters':
                style = event['data']
                yield style

def props_of_style(style):
    parser = cssutils.CSSParser(
        loglevel=logging.ERROR,
        raiseExceptions=True,
        validate=False)
    stylesheet = parser.parseString(style)
    for rule in stylesheet:
        if rule.type != rule.STYLE_RULE:
            continue
        for prop in rule.style:
            yield prop.name, prop.value

def process((root, dirname, htmls)):
    result = []
    for html in htmls:
        htmlpath = os.path.join(root, dirname, html)
        for i, style in enumerate(styles_of_html(htmlpath)):
            try:
                for prop, value in props_of_style(style):
                    value = value.encode('utf-8')
                    result.append([dirname, html, i+1, prop, value])
            except:
                result.append([dirname, html, i+1, 'PARSEFAIL', '100%'])
    return dirname, result

def main(root):
    sys.stdout.write('css\r\n')
    writer = csv.writer(sys.stdout)
    with concurrent.futures.ProcessPoolExecutor() as executor:
        for dirname, result in executor.map(process, htmls_of_path(root)):
            print >>sys.stderr, dirname
            writer.writerows(result)

if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) != 1:
        print 'Usage: index_css_test.py root'
        sys.exit()
    root = args[0]
    main(root)
