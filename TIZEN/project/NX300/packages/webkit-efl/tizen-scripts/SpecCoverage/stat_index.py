import sys
import csv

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

def main(indexfile):
    writer = csv.writer(sys.stdout)
    mode, index = read_index(indexfile)
    for prop in sorted(index):
        count = len(index[prop])
        writer.writerow([prop, count])

if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) != 1:
        print 'Usage: stat_index.py index'
        sys.exit()
    indexfile = args[0]
    main(indexfile)
