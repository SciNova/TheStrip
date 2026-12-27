#!/usr/bin/env python3
import csv
import json
import re
import markdown

from jinja2 import Template

CSV_PATH = 'library.csv'
OUTPUT_PATH = '../var/v0/Library.js'
JSON_PATH = '../var/library.json'

TEMPLATE = Template("""\
export class Library {
	static AppID = Object.freeze({
{% for row in rows %}\t\t{{ row.key }}: {{ row.id }},
{% endfor %}\t});
	static COUNT = {{ count }};
	static apps = [
{% for ref in apps %}\t\t{{ ref }},
{% endfor %}\t];
	static games = [
{% for ref in games %}\t\t{{ ref }},
{% endfor %}\t];
	static extra = [
{% for ref in extra %}\t\t{{ ref }},
{% endfor %}\t];
}
""")


def row_ref(row):
	return f"Library.AppID.{row['key']}"


def to_const_key(name):
	s = re.sub(r'(?<=[a-zA-Z])(?=[0-9])', '_', name)
	s = re.sub(r'(?<=[a-z])(?=[A-Z])', '_', s)
	s = re.sub(r'(?<=[A-Z])(?=[A-Z][a-z])', '_', s)
	return s.upper()


def read_csv_rows():
	rows = []
	with open(CSV_PATH, newline='') as f:
		reader = csv.DictReader(f)
		for row in reader:
			row['id'] = int(row['id'])
			row['key'] = to_const_key(row['name'].replace(' ', ''))
			rows.append(row)
	return rows


def update_descriptions(rows):
	md = markdown.Markdown()
	for row in rows:
		html = md.reset().convert(row['description'])
		row['description'] = re.sub(r'\s+', ' ', html).strip()
	return rows


def partition_rows(rows):
	apps, games, extras = [], [], []
	for row in rows:
		if row['id'] < 100:
			apps.append(row)
		elif row['id'] < 200:
			games.append(row)
		else:
			extras.append(row)
	return apps, games, extras


def main():
	rows = read_csv_rows()
	rows = update_descriptions(rows)

	apps, games, extras = partition_rows(rows)

	count = len(apps) + len(games)
	out = TEMPLATE.render(
		rows=apps + games + extras,
		count=count,
		apps=[row_ref(row) for row in apps],
		games=[row_ref(row) for row in games],
		extra=[row_ref(row) for row in extras],
	)
	with open(OUTPUT_PATH, 'w') as f:
		f.write(out)

	library = {
		'COUNT': count,
		'apps': [row['id'] for row in apps],
		'games': [row['id'] for row in games],
		'extra': [row['id'] for row in extras],
		'library': [
			{'id': row['id'], 'name': row['name'], 'description': row['description']}
			for row in apps + games + extras
		],
	}
	with open(JSON_PATH, 'w') as f:
		json.dump(library, f, indent='\t', ensure_ascii=False)
		f.write('\n')

	print(f"Generated {OUTPUT_PATH} and {JSON_PATH}")


if __name__ == '__main__':
	main()
