#!/usr/bin/env python3
import csv
import json
import os
from datetime import datetime
from io import BytesIO
from flask import Flask, render_template, send_from_directory, send_file, abort, request, redirect
from jinja2 import ChoiceLoader, DictLoader
from PIL import Image, ImageDraw, ImageFont
import markdown

ROOT = os.path.dirname(os.path.abspath(__file__))
V0 = os.path.join(ROOT, 'v0')

app = Flask(__name__)

app.jinja_env.globals['len'] = len

DOCS_SECTIONS = ['docs', 'log']
DOCS_MD_EXTENSIONS = ['extra', 'toc']

DOCS_MAIN = """{% extends "base.html" %}
{% block content %}
{% if folders or files %}
<ul>
	{% for f in folders %}
	<li><a href="/{{ section }}/{{ path }}{{ f }}/">{{ f }}/</a></li>
	{% endfor %}
	{% for f in files %}
	<li><a href="/{{ section }}/{{ path }}{{ f }}">{{ f }}</a></li>
	{% endfor %}
</ul>
{% else %}
<p>(empty)</p>
{% endif %}
{% endblock %}"""

DOCS_DOC = """{% extends "base.html" %}
{% block content %}
{{ html|safe }}
<hr>
<a href="/{{ section }}/{{ path }}/edit">Edit</a>
{% endblock %}"""

DOCS_EDIT = """{% extends "base.html" %}
{% block content %}
<form action="/{{ section }}/{{ path }}/save" method="post">
	<textarea name="content" rows="30">{{ text }}</textarea>
	<br>
	<button type="submit">Save</button>
</form>
{% endblock %}"""

app.jinja_loader = ChoiceLoader([app.jinja_loader, DictLoader({
	'DOCS_MAIN': DOCS_MAIN,
	'DOCS_DOC': DOCS_DOC,
	'DOCS_EDIT': DOCS_EDIT,
})])

FILES_MAIN = """{% extends "base.html" %}
{% block content %}
{% if folders or files %}
<ul>
	{% for f in folders %}
	<li><a href="/files/{{ path }}{{ f }}/">{{ f }}/</a></li>
	{% endfor %}
	{% for f in files %}
	<li><a href="/files/{{ path }}{{ f }}">{{ f }}</a></li>
	{% endfor %}
</ul>
{% else %}
<p>(empty)</p>
{% endif %}
{% endblock %}"""

FILES_VIEW = """{% extends "base.html" %}
{% block content %}
<pre>{{ text }}</pre>
<hr>
<a href="/files/{{ path }}/edit">Edit</a>
{% endblock %}"""

FILES_EDIT = """{% extends "base.html" %}
{% block content %}
<form action="/files/{{ path }}/save" method="post">
	<textarea name="content" rows="30">{{ text }}</textarea>
	<br>
	<button type="submit">Save</button>
</form>
{% endblock %}"""

app.jinja_loader.loaders[1].mapping.update({
	'FILES_MAIN': FILES_MAIN,
	'FILES_VIEW': FILES_VIEW,
	'FILES_EDIT': FILES_EDIT,
})

def _docs_path(root, rel):
	full = os.path.normpath(os.path.join(root, rel))
	if full != root and not full.startswith(root + os.sep):
		abort(404)
	return full

FONTS_DIR = os.path.join(ROOT, 'fonts')
LOGO_FONT_PATH = os.path.join(FONTS_DIR, 'nasalization.otf')
LOGO_STRIP_SIZE = 100
LOGO_GAP = 12
LOGO_COLOR = (255, 255, 255, 255)
LOGO_RGB_COLORS = [(230, 115, 115, 255), (52, 219, 52, 255), (139, 139, 235, 255)]

def _text_image(text, font):
	bbox = font.getbbox(text)
	width, height = bbox[2] - bbox[0], bbox[3] - bbox[1]
	img = Image.new('RGBA', (width, height), (0, 0, 0, 0))
	ImageDraw.Draw(img).text((-bbox[0], -bbox[1]), text, fill=LOGO_COLOR, font=font)
	return img

def _colored_text_image(text, font, colors):
	bbox = font.getbbox(text)
	width = round(font.getlength(text)) - bbox[0]
	height = bbox[3] - bbox[1]
	img = Image.new('RGBA', (width, height), (0, 0, 0, 0))
	draw = ImageDraw.Draw(img)
	x = -bbox[0]
	for ch, color in zip(text, colors):
		draw.text((x, -bbox[1]), ch, fill=color, font=font)
		x += font.getlength(ch)
	return img

GAME_SEARCH_DIRS = ['v0/programs/{game}', 'v0/programs-extra/{game}']
LIBRARY_CSV = os.path.join(V0, 'library.csv')
SETTINGS_PATH = os.path.join(ROOT, 'var', 'settings.json')
LIBRARY_JSON = os.path.join(ROOT, 'var', 'library.json')
RECORDINGS_DIR = os.path.join(ROOT, 'video', 'recordings')

@app.route('/')
def index():
	apps, games, extras = [], [], []
	with open(LIBRARY_CSV, newline='') as f:
		reader = csv.reader(f)
		for row in reader:
			if row[0] == 'id':
				continue
			gid = int(row[0])
			name = row[1]
			if gid <= 100:
				apps.append((gid, name))
			elif gid <= 200:
				games.append((gid, name))
			else:
				extras.append((gid, name))
	return render_template('playground.html', apps=apps, games=games, extras=extras)

@app.route('/products')
def products():
	return render_template('products.html')

@app.route('/customize', methods=['GET', 'POST'])
def customize():
    if request.method == 'POST':
        apps = json.loads(request.form['apps'])
        selected = [gid for gid in apps if gid is not None]

        default_order = []
        with open(LIBRARY_CSV, newline='', encoding='utf-8') as f:
            reader = csv.DictReader(f)
            for row in reader:
                gid = int(row['id'])
                if gid <= 200:
                    default_order.append(gid)

        if selected == default_order:
            if os.path.exists(SETTINGS_PATH):
                os.remove(SETTINGS_PATH)
        else:
            with open(SETTINGS_PATH, 'w') as f:
                json.dump({'apps': apps}, f)
        return redirect('/customize')

    apps, games, extras = [], [], []
    with open(LIBRARY_JSON, encoding='utf-8') as f:
        library = json.load(f)['library']
    for row in library:
        gid = row['id']
        name = row['name']
        desc = row['description']
        if gid <= 100:
            apps.append((gid, name, desc))
        elif gid <= 200:
            games.append((gid, name, desc))
        else:
            extras.append((gid, name, desc))

    selected = None
    if os.path.exists(SETTINGS_PATH):
        with open(SETTINGS_PATH, encoding='utf-8') as f:
            saved = json.load(f)
        selected = [gid for gid in saved.get('apps', []) if gid is not None]

    return render_template('customize.html', apps=apps, games=games, extras=extras, selected=selected)

@app.route('/games/<game>')
def game_page(game):
	for d in GAME_SEARCH_DIRS:
		d = d.format(game=game)
		if os.path.isfile(os.path.join(ROOT, d, f'{game}.js')):
			return render_template('game.html', game_js=game, game_class=game, game_dir=d)
	abort(404)

@app.route('/logo.png')
def logo():
	strip_font = ImageFont.truetype(LOGO_FONT_PATH, LOGO_STRIP_SIZE)
	strip_img = _text_image('STRIP', strip_font)

	rgb_size = LOGO_STRIP_SIZE
	rgb_font = ImageFont.truetype(LOGO_FONT_PATH, rgb_size)
	rgb_bbox = rgb_font.getbbox('RGB')
	rgb_size = round(rgb_size * strip_img.height / (rgb_bbox[2] - rgb_bbox[0]))
	rgb_font = ImageFont.truetype(LOGO_FONT_PATH, rgb_size)
	rgb_img = _colored_text_image('RGB', rgb_font, LOGO_RGB_COLORS).rotate(90, expand=True)

	width = rgb_img.width + LOGO_GAP + strip_img.width
	height = max(rgb_img.height, strip_img.height)
	logo_img = Image.new('RGBA', (width, height), (0, 0, 0, 0))
	logo_img.paste(rgb_img, (0, (height - rgb_img.height) // 2), rgb_img)
	logo_img.paste(strip_img, (rgb_img.width + LOGO_GAP, (height - strip_img.height) // 2), strip_img)

	buf = BytesIO()
	logo_img.save(buf, 'PNG')
	buf.seek(0)
	return send_file(buf, mimetype='image/png')

def _register_docs_section(section):
	base = os.path.join(ROOT, section)

	def edit(path):
		md = _docs_path(base, path + '.md')
		if not os.path.isfile(md):
			abort(404)
		with open(md, 'r', encoding='utf-8') as f:
			text = f.read()
		return render_template('DOCS_EDIT', section=section, path=path, text=text)

	def save(path):
		md = _docs_path(base, path + '.md')
		if not os.path.isfile(md):
			abort(404)
		text = request.form.get('content', '').replace('\r\n', '\n')
		with open(md, 'w', encoding='utf-8') as f:
			f.write(text)
		return redirect(f'/{section}/' + path)

	def main(path):
		if path.endswith('.md') and os.path.isfile(_docs_path(base, path)):
			path = path[:-3]
		if path == '' or path.endswith('/'):
			dir_path = _docs_path(base, path if path else '.')
			index = os.path.join(dir_path, 'index.md')
			if os.path.isfile(index):
				with open(index, 'r', encoding='utf-8') as f:
					text = f.read()
				html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
				return render_template('DOCS_DOC', section=section, path=path + 'index', html=html)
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
			return render_template('DOCS_MAIN', section=section, path=path, folders=folders, files=files)
		md = _docs_path(base, path + '.md')
		if os.path.isfile(md):
			with open(md, 'r', encoding='utf-8') as f:
				text = f.read()
			html = markdown.markdown(text, extensions=DOCS_MD_EXTENSIONS)
			return render_template('DOCS_DOC', section=section, path=path, html=html)
		full = _docs_path(base, path)
		if os.path.isdir(full):
			return redirect(f'/{section}/' + path + '/')
		if os.path.isfile(full):
			return send_file(full)
		abort(404)

	app.add_url_rule(f'/{section}/<path:path>/edit', f'{section}_edit', edit)
	app.add_url_rule(f'/{section}/<path:path>/save', f'{section}_save', save, methods=['POST'])
	app.add_url_rule(f'/{section}/', f'{section}_main', main, defaults={'path': ''})
	app.add_url_rule(f'/{section}/<path:path>', f'{section}_main', main, strict_slashes=False)

for _section in DOCS_SECTIONS:
	_register_docs_section(_section)

FILES_ROOT = ROOT

@app.route('/files/<path:path>/edit')
def files_edit(path):
	full = _docs_path(FILES_ROOT, path)
	if not os.path.isfile(full):
		abort(404)
	with open(full, 'r', encoding='utf-8') as f:
		text = f.read()
	return render_template('FILES_EDIT', path=path, text=text)

@app.route('/files/<path:path>/save', methods=['POST'])
def files_save(path):
	full = _docs_path(FILES_ROOT, path)
	if not os.path.isfile(full):
		abort(404)
	text = request.form.get('content', '').replace('\r\n', '\n')
	with open(full, 'w', encoding='utf-8') as f:
		f.write(text)
	return redirect('/files/' + path)

@app.route('/files/', defaults={'path': ''})
@app.route('/files/<path:path>', strict_slashes=False)
def files_main(path):
	full = _docs_path(FILES_ROOT, path if path else '.')
	if path == '' or path.endswith('/') or os.path.isdir(full):
		dir_path = full
		folders = []
		files = []
		for name in sorted(os.listdir(dir_path)):
			if name.startswith('.'):
				continue
			if os.path.isdir(os.path.join(dir_path, name)):
				folders.append(name)
			else:
				files.append(name)
		return render_template('FILES_MAIN', path=path, folders=folders, files=files)
	if os.path.isfile(full):
		try:
			with open(full, 'r', encoding='utf-8') as f:
				text = f.read()
		except UnicodeDecodeError:
			return send_file(full)
		return render_template('FILES_VIEW', path=path, text=text)
	abort(404)

@app.route('/record', methods=['POST'])
def record():
	body = request.get_json()
	game = body['game']
	filename = f"{game}-{datetime.now().strftime('%Y%m%d%H%M%S')}.rec"
	path = os.path.join(RECORDINGS_DIR, filename)
	entries = ',\n'.join(f'  {json.dumps(entry)}' for entry in body['recording'])
	text = (
		'{\n'
		f' "seed": {json.dumps(body["seed"])},\n'
		f' "resolution": {json.dumps(body["resolution"])},\n'
		' "recording": [\n'
		f'{entries}\n'
		' ]\n'
		'}'
	)
	with open(path, 'w') as f:
		f.write(text)
	return filename

@app.route('/<path:path>')
def serve_file(path):
	return send_from_directory(ROOT, path)

if __name__ == '__main__':
	#app.run(debug=True, host='strip.sfx', port=5000)
	app.run(debug=True, port=5000)