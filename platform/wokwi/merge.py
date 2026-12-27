"""Merges C/C++ sources and the headers they include into one file.

Usage: merge.py -I<dir>... -D<name>... -o <output> <source>...

Each #include "file" is replaced by that file, the first time only.
#include <file> is left as it is.
"""
import argparse
import re
from pathlib import Path

parser = argparse.ArgumentParser()
parser.add_argument('-I', dest='dirs', action='append', default=[])
parser.add_argument('-D', dest='defines', action='append', default=[])
parser.add_argument('-o', dest='output', required=True)
parser.add_argument('sources', nargs='+')
args = parser.parse_args()

seen = set()
lines = [f'#define {name}' for name in args.defines]


def find(name, folder):
	for directory in [folder, *map(Path, args.dirs)]:
		if (directory / name).is_file():
			return directory / name
	raise SystemExit(f'merge.py: {name} not found')


def merge(path):
	if path.resolve() in seen:
		return
	seen.add(path.resolve())
	lines.append(f'// ---- {path}')
	for line in path.read_text().splitlines():
		include = re.match(r'\s*#include "([^"]+)"', line)
		if include:
			merge(find(include[1], path.parent))
		else:
			lines.append(line)


for source in args.sources:
	merge(Path(source))

Path(args.output).write_text('\n'.join(lines) + '\n')
