#!/usr/bin/env python3
import csv
import os
import re
from flask import Flask, render_template_string, send_file, abort, request, redirect
import markdown

ROOT = os.path.dirname(os.path.abspath(__file__))

app = Flask(__name__)

DOCS_MD_EXTENSIONS = ['extra', 'toc']
LIBRARY_CSV = os.path.join(ROOT, '..', 'v0', 'library.csv')


def library_rows():
	with open(LIBRARY_CSV, newline='', encoding='utf-8') as f:
		return [row for row in csv.DictReader(f) if row['description']]


def library_index():
	text = '# Library\n\n'
	for row in library_rows():
		blocks = [b.strip() for b in row['description'].split('\n\n') if b.strip()]
		snapshots = [b for b in blocks if b.startswith('![')]
		paragraph = next((b for b in blocks if not b.startswith('#') and not b.startswith('![')), '')
		text += f"### [{row['name']}](library/{row['name'].replace(' ', '')}.md)\n\n"
		text += ''.join(s + '\n\n' for s in snapshots) + paragraph + '\n\n'
	return text


def library_page(name):
	for row in library_rows():
		if row['name'].replace(' ', '') == name:
			return row['description']
	return None


@app.context_processor
def menu():
	with open(os.path.join(ROOT, 'index.md'), 'r', encoding='utf-8') as f:
		text = re.split(r'^# ', f.read(), maxsplit=1, flags=re.M)[0]
	html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
	html = re.sub(r'<(/?)h2\b[^>]*>', r'<\1h3>', html)
	html = re.sub(r'<p>(<a [^>]*>[^<]*</a>)</p>', r'\1', html)
	html = re.sub(r'<(/?)p>', r'<\1div>', html)
	html = re.sub(r'href="(?![a-z]+:|/|#)', 'href="/', html)
	html = html.replace('href="/index.md"', 'href="/"')
	return {'nav': html}

HEAD = """<!DOCTYPE html>
<html>
<head>
	<title>The Strip</title>
	<meta name="viewport" content="width=device-width, initial-scale=1">
	<link rel="preconnect" href="https://fonts.googleapis.com">
	<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
	<link href="https://fonts.googleapis.com/css2?family=Ubuntu:wght@400;500;700&display=swap" rel="stylesheet">
	<link rel="stylesheet" href="/styles.css">
</head>
<body>
	<div id="topBar">
		<button id="menuToggle">☰</button>
		<a id="logo" href="/"><img src="/logo.png" alt="The Strip"></a>
		<a class="siteLink" href="http://127.0.0.1:5000/">skr</a>
		<a class="siteLink" href="http://127.0.0.2:5000/">pub</a>
		<a class="siteLink" href="http://127.0.0.3:5000/">play</a>
	</div>
	<nav id="nav">
{{ nav|safe }}
	</nav>
	<main>
"""

FOOT = """
	</main>
	<script>
		const toggle = document.getElementById('menuToggle');
		const nav = document.getElementById('nav');

		toggle.addEventListener('click', (event) => {
			event.stopPropagation();
			nav.classList.toggle('open');
			document.documentElement.classList.toggle('menuOpen', nav.classList.contains('open'));
		});

		document.addEventListener('click', (event) => {
			if (nav.classList.contains('open') && !nav.contains(event.target) && !toggle.contains(event.target)) {
				nav.classList.remove('open');
				document.documentElement.classList.remove('menuOpen');
			}
		});
	</script>
</body>
</html>"""

DOCS_MAIN = HEAD + """{% if folders or files %}
<ul>
	{% for f in folders %}
	<li><a href="/{{ path }}{{ f }}/">{{ f }}/</a></li>
	{% endfor %}
	{% for f in files %}
	<li><a href="/{{ path }}{{ f }}">{{ f }}</a></li>
	{% endfor %}
</ul>
{% else %}
<p>(empty)</p>
{% endif %}""" + FOOT

DOCS_DOC = HEAD + """{{ html|safe }}
<hr>
<a href="/{{ path }}/edit">Edit</a>""" + FOOT

DOCS_EDIT = HEAD + """<form action="/{{ path }}/save" method="post">
	<textarea name="content" rows="30">{{ text }}</textarea>
	<br>
	<button type="submit">Save</button>
</form>""" + FOOT

ERROR = HEAD + """<h1>{{ code }}</h1>
<p>{{ message }}</p>""" + FOOT

ERRORS = {
	401: 'This page needs a sekrit login.',
	403: "You can't see this. Retrying is futile.",
	404: 'The page was not found, but we have plenty of others.',
	410: "It was here. Now it isn't.",
	500: 'The server made a boo-boo.',
}


@app.route('/<path:path>/edit')
def edit(path):
	md = os.path.join(ROOT, path + '.md')
	if not os.path.isfile(md):
		abort(404)
	with open(md, 'r', encoding='utf-8') as f:
		text = f.read()
	return render_template_string(DOCS_EDIT, path=path, text=text)


@app.route('/<path:path>/save', methods=['POST'])
def save(path):
	md = os.path.join(ROOT, path + '.md')
	if not os.path.isfile(md):
		abort(404)
	text = request.form.get('content', '').replace('\r\n', '\n')
	with open(md, 'w', encoding='utf-8') as f:
		f.write(text)
	return redirect('/' + path)


@app.route('/', defaults={'path': ''})
@app.route('/<path:path>', strict_slashes=False)
def main(path):
	page = path[:-3] if path.endswith('.md') else path
	if page == 'Library':
		html = markdown.markdown(library_index(), extensions=DOCS_MD_EXTENSIONS)
		return render_template_string(DOCS_DOC, path=page, html=html)
	if page.startswith('library/'):
		text = library_page(page[len('library/'):])
		if text is None:
			abort(404)
		html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
		return render_template_string(DOCS_DOC, path=page, html=html)
	if path.endswith('.md') and os.path.isfile(os.path.join(ROOT, path)):
		path = path[:-3]
	if path == '' or path.endswith('/'):
		dir_path = os.path.join(ROOT, path)
		index = os.path.join(dir_path, 'index.md')
		if os.path.isfile(index):
			with open(index, 'r', encoding='utf-8') as f:
				text = f.read()
			if path == '':
				parts = re.split(r'^# ', text, maxsplit=1, flags=re.M)
				if len(parts) == 2:
					text = '# ' + parts[1]
			html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
			return render_template_string(DOCS_DOC, path=path + 'index', html=html)
		folders = []
		files = []
		for name in sorted(os.listdir(dir_path)):
			if name.startswith('.'):
				continue
			full = os.path.join(dir_path, name)
			if os.path.isdir(full):
				folders.append(name)
			elif name.endswith('.md'):
				files.append(name[:-3])
		return render_template_string(DOCS_MAIN, path=path, folders=folders, files=files)
	md = os.path.join(ROOT, path + '.md')
	if os.path.isfile(md):
		with open(md, 'r', encoding='utf-8') as f:
			text = f.read()
		html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
		return render_template_string(DOCS_DOC, path=path, html=html)
	full = os.path.join(ROOT, path)
	if os.path.isdir(full):
		return redirect('/' + path + '/')
	if os.path.isfile(full):
		return send_file(full)
	abort(404)


def error_page(e):
	return render_template_string(ERROR, code=e.code, message=ERRORS[e.code]), e.code

for _code in ERRORS:
	app.register_error_handler(_code, error_page)


if __name__ == '__main__':
	app.run(debug=True, port=5000)
