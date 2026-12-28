#!/usr/bin/env python3
import csv
import json
import os
import re
from io import BytesIO
from flask import Flask, render_template_string, send_file, abort, request, redirect, session
import markdown
from brand.brand import website_logo

ROOT = os.path.dirname(os.path.abspath(__file__))

app = Flask(__name__)
app.secret_key = 'playground'

DOCS_MD_EXTENSIONS = ['extra', 'toc']
USERS_CSV = os.path.join(ROOT, 'var', 'users.csv')
STRIPS_CSV = os.path.join(ROOT, 'var', 'strips.csv')
SETTINGS_DIR = os.path.join(ROOT, 'var', 'settings')
LIBRARY_JSON = os.path.join(ROOT, '..', 'var', 'library.json')      # v0's list, until the new kernal has its own
LIBRARY_CSV = os.path.join(ROOT, '..', 'v0', 'library.csv')


def library_menu():
	with open(LIBRARY_CSV, newline='', encoding='utf-8') as f:
		rows = list(csv.DictReader(f))
	groups = [
		('Apps', [r for r in rows if r['core'] and not r['game']]),
		('Games', [r for r in rows if r['core'] and r['game']]),
		('Extra', [r for r in rows if not r['core']]),
	]
	text = ''
	for title, group in groups:
		text += f'## {title}\n\n'
		for r in group:
			name = r['name'].replace(' ', '')
			# only programs with a wasm build are links; the rest show, greyed out
			if os.path.isfile(os.path.join(ROOT, 'wasm', name + '.js')):
				text += f"[{r['name']}](/play/{name})\n\n"
			else:
				text += f"<span class=\"unbuilt\">{r['name']}</span>\n\n"
	return text


def find_user(uid):
	with open(USERS_CSV, newline='', encoding='utf-8') as f:
		for row in csv.DictReader(f):
			if row['id'] == uid:
				return row
	return None


@app.context_processor
def menu():
	with open(os.path.join(ROOT, 'index.md'), 'r', encoding='utf-8') as f:
		text = re.split(r'^# ', f.read(), maxsplit=1, flags=re.M)[0]
	text = text.rstrip() + '\n\n' + library_menu()
	html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
	html = re.sub(r'<(/?)h2\b[^>]*>', r'<\1h3>', html)
	html = re.sub(r'<p>(<a [^>]*>[^<]*</a>)</p>', r'\1', html)
	html = re.sub(r'<(/?)p>', r'<\1div>', html)
	html = re.sub(r'href="(?![a-z]+:|/|#)', 'href="/', html)
	html = html.replace('href="/index.md"', 'href="/"')
	return {'nav': html}


@app.context_processor
def current_user():
	uid = session.get('user_id')
	return {'user': find_user(str(uid)) if uid else None}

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
		{% if user %}
		<a class="siteLink userName" href="/me">{{ user.first_name }}</a>
		<form action="/logout" method="post"><button>out</button></form>
		{% else %}
		<form action="/login" method="post"><button>in</button></form>
		{% endif %}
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

ME = HEAD + """<h1>{{ user.first_name }}</h1>
<h2>My Strips</h2>
<table>
	<tr><th>Name</th><th>MAC</th></tr>
	{% for s in strips %}
	<tr><td><a href="/me/strips/{{ s.id }}">{{ s.name }}</a></td><td>{{ s.mac }}</td></tr>
	{% endfor %}
</table>""" + FOOT

STRIP = HEAD + """<h1>{{ strip.name }}</h1>
<p>{{ strip.mac }}</p>

<h2>Customize</h2>

<form id="saveForm" method="post" action="/me/strips/{{ strip.id }}">
	<input type="hidden" name="apps" id="appsInput">
	<button type="submit">Burn to strip</button>
	<button type="submit" id="resetBtn">Reset</button>
</form>

<ul id="selectedList"></ul>

<script>
	const CUSTOMIZE_ITEMS = {{ items|tojson }};
	const SELECTED_ORDER = {{ selected|tojson }};

	const selectedList = document.getElementById('selectedList');
	const saveForm = document.getElementById('saveForm');
	const appsInput = document.getElementById('appsInput');
	const TOTAL = CUSTOMIZE_ITEMS.length;

	function makeRow({ gid, name, desc }, checked) {
		const li = document.createElement('li');
		li.dataset.gid = gid;
		li.innerHTML = `<input type="checkbox" class="selectToggle" ${checked ? 'checked' : ''}><button type="button" class="moveUp">&#9650;</button><button type="button" class="moveDown">&#9660;</button><span class="name">${name}</span><div class="desc" style="display:none">${desc}</div>`;
		return li;
	}

	function updateButtons() {
		const rows = [...selectedList.children];
		const checkedCount = rows.filter(r => r.querySelector('.selectToggle').checked).length;
		rows.forEach((r, i) => {
			r.querySelector('.moveUp').disabled = i === 0;
			r.querySelector('.moveDown').disabled = i === rows.length - 1;
			const t = r.querySelector('.selectToggle');
			t.disabled = t.checked && checkedCount === 1;
		});
	}

	function handleClick(e) {
		const row = e.target.closest('li');
		if (!row) return;
		if (e.target.classList.contains('moveUp')) {
			const p = row.previousElementSibling;
			if (p) row.parentNode.insertBefore(row, p);
			updateButtons();
		} else if (e.target.classList.contains('moveDown')) {
			const n = row.nextElementSibling;
			if (n) row.parentNode.insertBefore(n, row);
			updateButtons();
		} else if (e.target.classList.contains('name')) {
			const d = row.querySelector('.desc');
			d.style.display = d.style.display === 'none' ? '' : 'none';
		}
	}

	function handleChange(e) {
		if (!e.target.classList.contains('selectToggle')) return;
		updateButtons();
	}

	let orderedItems = CUSTOMIZE_ITEMS;
	let isSelected = () => true;
	if (SELECTED_ORDER) {
		const itemsByGid = new Map(CUSTOMIZE_ITEMS.map(item => [item.gid, item]));
		const selectedGids = new Set(SELECTED_ORDER);
		const selectedItems = SELECTED_ORDER.map(gid => itemsByGid.get(gid)).filter(Boolean);
		const unselectedItems = CUSTOMIZE_ITEMS.filter(item => !selectedGids.has(item.gid));
		orderedItems = selectedItems.concat(unselectedItems);
		isSelected = (item) => selectedGids.has(item.gid);
	}

	for (const item of orderedItems) selectedList.appendChild(makeRow(item, isSelected(item)));
	updateButtons();

	selectedList.addEventListener('click', handleClick);
	selectedList.addEventListener('change', handleChange);

	saveForm.addEventListener('submit', (e) => {
		if (e.submitter && e.submitter.id === 'resetBtn') {
			appsInput.value = JSON.stringify(CUSTOMIZE_ITEMS.map(item => item.gid));
			return;
		}
		const ids = [...selectedList.children].filter(li => li.querySelector('.selectToggle').checked).map(li => parseInt(li.dataset.gid, 10));
		const arr = new Array(TOTAL).fill(null);
		ids.forEach((id, i) => arr[i] = id);
		appsInput.value = JSON.stringify(arr);
	});
</script>""" + FOOT

PLAY = HEAD + """<div id="app" class="play">
<div id="strip"></div>
<div id="pads">
	<div class="padColumn">
		<div class="systemRow" data-pad="0"></div>
		<div id="pad"></div>
	</div>
	<div class="padColumn">
		<div class="systemRow" data-pad="1"></div>
		<div id="pad2"></div>
	</div>
</div>
<div id="bottomBar">
	<button id="panelSwapHomePrev">-</button>
	<button id="panelSwapHome">+</button>
	<button data-resolution="120">120</button>
	<button data-resolution="60">60</button>
	<button data-resolution="40">40</button>
	<button data-resolution="30">30</button>
	<button id="panelSwapGuest">-</button>
	<button id="panelSwapGuestNext">+</button>
	<button id="view3DToggle">3D</button>
	<button id="composeToggle">C</button>
	<button id="debugToggle">LOG</button>
	<button id="helpToggle">?</button>
</div>
</div>

<template id="help">{% include "help.html" %}</template>
<script>
	// the resolution the program starts at: from the address, or the last one used in this browser
	var resolution = {{ resolution }};
</script>
{% if wasm %}
<script>
	var Module = { onRuntimeInitialized: () => {
		// runs before main(), so the program starts at the page's resolution
		Module.ccall('set_resolution', null, ['number'], [resolution]);
		window.wasmReady = true;
		if (window.onWasmReady) window.onWasmReady();
	} };
</script>
<script src="/wasm/{{ name }}.js"></script>
{% endif %}
<script src="/three.js"></script>
<script type="module" src="/play.js"></script>""" + FOOT

ERROR = HEAD + """<h1>{{ code }}</h1>
<p>{{ message }}</p>""" + FOOT

ERRORS = {
	401: 'This page needs a sekrit login.',
	403: "You can't see this. Retrying is futile.",
	404: 'The page was not found, but we have plenty of others.',
	410: "It was here. Now it isn't.",
	500: 'The server made a boo-boo.',
}


@app.route('/login', methods=['POST'])
def login():
	session['user_id'] = '1'      # fake login: always the first user in users.csv
	return redirect('/me')


@app.route('/logout', methods=['POST'])
def logout():
	session.pop('user_id', None)
	return redirect('/')


def my_strips():
	uid = session.get('user_id')
	if not uid or not find_user(str(uid)):
		abort(401)
	strips = []
	with open(STRIPS_CSV, newline='', encoding='utf-8') as f:
		for row in csv.DictReader(f):
			if row['user_id'] == str(uid):
				mac = row['mac']
				strips.append({'id': mac, 'name': row['name'], 'mac': ':'.join(mac[i:i + 2] for i in range(0, 12, 2))})
	return strips


@app.route('/me')
def me():
	return render_template_string(ME, strips=my_strips())


@app.route('/me/strips/<mac>', methods=['GET', 'POST'])
def strip_page(mac):
	strip = next((s for s in my_strips() if s['id'] == mac), None)
	if not strip:
		abort(404)

	with open(LIBRARY_JSON, encoding='utf-8') as f:
		library = json.load(f)['library']
	items = [{'gid': row['id'], 'name': row['name'], 'desc': row['description']} for row in library if row['id'] <= 200]
	settings_path = os.path.join(SETTINGS_DIR, mac + '.json')

	if request.method == 'POST':
		apps = json.loads(request.form['apps'])
		selected = [gid for gid in apps if gid is not None]
		if selected == [item['gid'] for item in items]:
			if os.path.exists(settings_path):
				os.remove(settings_path)
		else:
			os.makedirs(SETTINGS_DIR, exist_ok=True)
			with open(settings_path, 'w') as f:
				json.dump({'apps': apps}, f)
		return redirect('/me/strips/' + mac)

	selected = None
	if os.path.exists(settings_path):
		with open(settings_path, encoding='utf-8') as f:
			selected = [gid for gid in json.load(f).get('apps', []) if gid is not None]
	return render_template_string(STRIP, strip=strip, items=items, selected=selected)


@app.route('/play/<name>')
def play(name):
	with open(LIBRARY_CSV, newline='', encoding='utf-8') as f:
		if not any(r['name'].replace(' ', '') == name for r in csv.DictReader(f)):
			abort(404)
	wasm = os.path.isfile(os.path.join(ROOT, 'wasm', name + '.js'))
	# a resolution in the address wins and is remembered; without one, the last one is kept
	resolution = request.args.get('resolution', type=int)
	if resolution:
		session['resolution'] = resolution
	else:
		resolution = session.get('resolution', 120)
	return render_template_string(PLAY, name=name, wasm=wasm, resolution=resolution)


@app.route('/logo.png')
def logo():
	buf = BytesIO()
	website_logo(68).save(buf, 'PNG')
	buf.seek(0)
	return send_file(buf, mimetype='image/png')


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
