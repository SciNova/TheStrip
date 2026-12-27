SOURCES = main.cpp
DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

.PHONY: wasm host arduino clean

wasm:
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/wasm && em++ $(SOURCES) -o build/application.js -s MODULARIZE=1 -s EXPORT_NAME=ApplicationModule -s EXPORT_ES6=1 -s ENVIRONMENT=web -s ALLOW_MEMORY_GROWTH=1 --bind -O2"

host:
	g++ -std=c++17 -O2 $(SOURCES) -o build/application

arduino:
	@echo "arduino target not implemented yet"

clean:
	rm -f build/application build/application.js build/application.wasm
