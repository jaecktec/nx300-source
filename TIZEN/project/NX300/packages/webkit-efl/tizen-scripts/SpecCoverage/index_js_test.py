import sys
import os
import concurrent.futures
import csv
import html5lib
from html5lib import treewalkers
import jsparser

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

def scripts_of_html(html):
    with open(html) as f:
        tree = html5lib.parse(f, treebuilder='simpletree')
    walker = treewalkers.getTreeWalker('simpletree')
    in_script = False
    for event in walker(tree):
        etype = event['type']
        if etype == 'StartTag':
            name = event['name']
            if name == 'script':
                src = get_attr(event, 'src')
                if src:
                    if src.startswith('script-tests'):
                        htmldir = os.path.dirname(html)
                        scriptfile = os.path.join(htmldir, src)
                        with open(scriptfile) as f:
                            script = f.read()
                        yield script
                    else:
                        yield ''
                else:
                    in_script = True
        elif etype == 'EndTag':
            name = event['name']
            if name == 'script':
                if in_script:
                    in_script = False
        elif in_script:
            if etype == 'Characters':
                script = event['data']
                if script.startswith('<!--'):
                    script = script.replace('<!--', '')
                if script.endswith('// -->'):
                    script = script.replace('// -->', '')
                yield script

def props_of_script(script):
    node = jsparser.parse(script)
    def walk(node):
        if node.type == 'DOT':
            prop = node[1]
            if prop.type == 'IDENTIFIER':
                yield prop.value, prop.lineno
        for i in range(len(node)):
            child = node[i]
            if not isinstance(child, jsparser.Node):
                continue
            for value in walk(child):
                yield value
        for a in vars(node):
            # BREAK/CONTINUE uplink
            if a == 'target':
                continue
            child = getattr(node, a)
            if not isinstance(child, jsparser.Node):
                continue
            for value in walk(child):
                yield value
    return walk(node)

def process((root, dirname, htmls)):
    result = []
    for html in htmls:
        htmlpath = os.path.join(root, dirname, html)
        for i, script in enumerate(scripts_of_html(htmlpath)):
            try:
                for prop, lineno in props_of_script(script):
                    result.append([dirname, html, i+1, prop, lineno])
            except:
                result.append([dirname, html, i+1, 'PARSEFAIL', 0])
    return dirname, result

def main(root):
    sys.stdout.write('js\r\n')
    writer = csv.writer(sys.stdout)
    with concurrent.futures.ProcessPoolExecutor() as executor:
        for dirname, result in executor.map(process, htmls_of_path(root)):
            print >>sys.stderr, dirname
            writer.writerows(result)

if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) != 1:
        print 'Usage: index_js_test.py root'
        sys.exit()
    root = args[0]
    main(root)
