#!/usr/bin/env python3
# Reads library.csv (the source of truth for game ids/names) and regenerates
# core/Library.js: the Library class, as a Jinja template rather than a
# separate template file.
# Also updates library.csv descriptions from README.md files.
import csv
import re
import os
import markdown

from jinja2 import Template

CSV_PATH = 'library.csv'
OUTPUT_PATH = 'core/Library.js'

TEMPLATE = Template("""\
export class Library {
{% for row in rows %}\tstatic {% if row.draft %}DRAFT_{% endif %}{{ row.key }} = {{ row.id }};
{% endfor %}\tstatic COUNT = {{ count }};
}
""")


def to_const_key(name):
	s = re.sub(r'(?<=[a-zA-Z])(?=[0-9])', '_', name)
	s = re.sub(r'(?<=[a-z])(?=[A-Z])', '_', s)
	s = re.sub(r'(?<=[A-Z])(?=[A-Z][a-z])', '_', s)
	return s.upper()


def read_csv_rows():
	"""Read CSV and return list of dicts with all columns preserved."""
	rows = []
	with open(CSV_PATH, newline='') as f:
		reader = csv.DictReader(f)
		fieldnames = reader.fieldnames
		for row in reader:
			row['id'] = int(row['id'])
			row['key'] = to_const_key(row['name'])
			# Determine folder: apps/ for id < 200, drafts/ for id >= 200
			if row['id'] < 200:
				row['folder'] = 'apps'
			else:
				row['folder'] = 'drafts'
			rows.append(row)
	return rows, fieldnames


def resolve_relative_urls(html, base_path):
	"""Rewrite src/href attributes that are relative paths (not absolute or
	external) to be relative to base_path, so they still resolve once the
	HTML is embedded in a page served from a different URL."""
	def repl(m):
		attr, url = m.group(1), m.group(2)
		if re.match(r'^(?:[a-z][a-z0-9+.-]*:|/|#)', url, re.IGNORECASE):
			return m.group(0)
		return f'{attr}="{base_path}{url}"'
	return re.sub(r'(src|href)="([^"]*)"', repl, html)


def update_descriptions(rows):
	"""For each row, if README.md exists in its folder, convert to single-line HTML."""
	md = markdown.Markdown()
	for row in rows:
		readme_dir = os.path.join(row['folder'], row['name'])
		readme_path = os.path.join(readme_dir, 'README.md')
		if os.path.exists(readme_path):
			with open(readme_path, 'r') as f:
				content = f.read()
			# Convert to HTML, then collapse to single line (preserve HTML tags)
			html = md.reset().convert(content)
			html = resolve_relative_urls(html, f'/{readme_dir}/')
			# Collapse whitespace to single line, but KEEP HTML tags
			html = re.sub(r'\s+', ' ', html).strip()
			row['description'] = html
		else:
			row['description'] = ""
	return rows


def write_csv(rows, fieldnames):
	"""Write rows back to CSV preserving all columns."""
	with open(CSV_PATH, 'w', newline='') as f:
		writer = csv.DictWriter(f, fieldnames=fieldnames)
		writer.writeheader()
		for row in rows:
			# Write only the original CSV fields (exclude 'key', 'folder')
			out_row = {k: row[k] for k in fieldnames}
			writer.writerow(out_row)


def partition_rows(rows):
	"""Partition into apps, games, drafts by ID range."""
	apps, games, drafts = [], [], []
	for row in rows:
		if row['id'] < 100:
			apps.append(row)
		elif row['id'] < 200:
			games.append(row)
		else:
			drafts.append(row)
	return apps, games, drafts


def main():
	# Read CSV (preserves all columns including description)
	rows, fieldnames = read_csv_rows()
	
	# Update descriptions from README.md files
	rows = update_descriptions(rows)
	
	# Write updated CSV back (preserves structure)
	write_csv(rows, fieldnames)
	
	# Partition for template
	apps, games, drafts = partition_rows(rows)
	
	# Prepare rows for template
	template_rows = []
	for row in apps + games:
		row['draft'] = False
		template_rows.append(row)
	for row in drafts:
		row['draft'] = True
		template_rows.append(row)
	
	# Generate Library.js
	count = len(apps) + len(games)
	out = TEMPLATE.render(rows=template_rows, count=count)
	with open(OUTPUT_PATH, 'w') as f:
		f.write(out)

	print(f"Updated descriptions in {CSV_PATH}, generated {OUTPUT_PATH}")


if __name__ == '__main__':
	main()