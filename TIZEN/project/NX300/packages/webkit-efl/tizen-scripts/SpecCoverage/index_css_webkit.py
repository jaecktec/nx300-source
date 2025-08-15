import sys
import os
import csv

def read_names(filename):
    with open(filename) as f:
        for line in f:
            line = line.rstrip()
            if not line:
                continue
            if line.startswith('//'):
                continue
            if line.startswith('#'):
                continue
            if '=' in line:
                names = line.split()
                for name in names:
                    if name != '=':
                        yield name
                continue
            name = line
            yield name

def main(root):
    sys.stdout.write('css\r\n')
    writer = csv.writer(sys.stdout)
    paths = 'Source/WebCore/css/CSSPropertyNames.in'.split('/')
    filename = os.path.join(root, *paths)
    for name in read_names(filename):
        writer.writerow([name])

if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) != 1:
        print 'Usage: index_css_webkit.py root'
        sys.exit()
    root = args[0]
    main(root)
