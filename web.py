import json
import os
from datetime import datetime
from flask import Flask, render_template, send_from_directory, abort, request

app = Flask(__name__, template_folder='.', static_folder='.', static_url_path='')

# Every game's .js lives in its own folder, either under apps/ or under
# drafts/. '/games/<name>' is just the page URL — unrelated to any of these
# real folder names — so there's no collision with static file serving to
# special-case here.
GAME_SEARCH_DIRS = ['apps/{game}', 'drafts/{game}']

@app.route('/')
def index():
	return render_template('index.html')

@app.route('/games/<game>')
def game_page(game):
	for d in GAME_SEARCH_DIRS:
		d = d.format(game=game)
		if os.path.isfile(os.path.join(d, f'{game}.js')):
			return render_template('game.html', game_js=game, game_class=game, game_dir=d)
	abort(404)

@app.route('/record', methods=['POST'])
def record():
	body = request.get_json()
	game = body['game']
	filename = f"{game}-{datetime.now().strftime('%Y%m%d%H%M%S')}.json"
	path = os.path.join('recordings', filename)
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
#	try:
	return send_from_directory('.', path)
#	except:
#		abort(404)

if __name__ == '__main__':
	app.run(debug=True, host='0.0.0.0', port=5000)
