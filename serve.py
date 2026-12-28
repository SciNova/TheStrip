#!/usr/bin/env python3
# Starts the three sites: our private one on 127.0.0.1, PUBLIC on 127.0.0.2, PLAYGROUND on 127.0.0.3.
# No debugger; the reloader restarts all three when any of their code changes.
import os
import sys
import threading
import importlib.util
from werkzeug.serving import make_server

ROOT = os.path.dirname(os.path.abspath(__file__))


def load(name, path):
	spec = importlib.util.spec_from_file_location(name, os.path.join(ROOT, path))
	module = importlib.util.module_from_spec(spec)
	sys.modules[name] = module      # so the reloader watches it too
	spec.loader.exec_module(module)
	return module.app


private = load('web', 'web.py')
public = load('public_web', 'PUBLIC/web.py')
playground = load('playground_web', 'PLAYGROUND/web.py')

# the reloader runs this script twice; start the other two only in the copy that serves
if os.environ.get('WERKZEUG_RUN_MAIN'):
	threading.Thread(target=make_server('127.0.0.2', 5000, public, threaded=True).serve_forever, daemon=True).start()
	threading.Thread(target=make_server('127.0.0.3', 5000, playground, threaded=True).serve_forever, daemon=True).start()

private.config['TEMPLATES_AUTO_RELOAD'] = True
playground.config['TEMPLATES_AUTO_RELOAD'] = True
private.run(host='127.0.0.1', port=5000, use_reloader=True)
