#!/usr/bin/env python3
import os

from flask import Flask, render_template, send_from_directory

ROOT = os.path.dirname(os.path.abspath(__file__))

app = Flask(__name__, template_folder='@@')


@app.route('/')
def index():
	return render_template('index.html')


@app.route('/wasm')
def wasm():
	return render_template('wasm.html')


@app.route('/wasm-cpp')
def wasm_cpp():
	return render_template('wasm-cpp.html')


@app.route('/<path:filename>')
def static_files(filename):
	return send_from_directory(ROOT, filename)


if __name__ == '__main__':
	app.run(port=5000, debug=True)
