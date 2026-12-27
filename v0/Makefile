# make library          ../var/library.json and ../var/v0/Library.js, after the icons
# make icons            programs/*/Icon/stage.js -> ../var/icons/*.svg
# make video NAME=x     ../video/recordings/x.rec -> ../export/x.mp4
# make videos           every recording
# make clean            removes the library and icons from ../var (not the finished videos)
#
# Only what changed is rebuilt. Icons and the library run here; the videos
# are rendered on the VPS (headless Chromium, ffmpeg) and copied back.

VAR      := ../var
CORE     := $(wildcard core/*.js core/*/*.js)
ICONS    := $(patsubst programs/%/Icon/stage.js,%,$(wildcard programs/*/Icon/stage.js))
VIDEOS   := $(basename $(notdir $(wildcard ../video/recordings/*.rec)))

VPS     := root@reubeninstitute.duckdns.org
VPS_DIR := /root/TheStrip-SEKRIT
on_vps   = ssh $(VPS) "cd $(VPS_DIR)/v0 && $(1)"

.PHONY: all library icons video videos clean
.SECONDEXPANSION:
# keep the icon .rec/.px steps in ../var/icons, not just the final .svg
.SECONDARY:

all: library

library: $(VAR)/library.json icons

icons: $(ICONS:%=$(VAR)/icons/%.svg)

clean:
	rm -rf $(VAR)/library.json $(VAR)/v0 $(VAR)/icons

video: ../export/$(NAME).mp4

videos: $(VIDEOS:%=../export/%.mp4)

$(VAR)/library.json: library.csv scripts/gen_library.py
	mkdir -p $(VAR)/v0
	python3 scripts/gen_library.py

$(VAR)/icons/%.rec: programs/$$*/Icon/stage.js programs/$$*/$$*.js $(CORE) $(VAR)/library.json
	mkdir -p $(@D)
	node $< $@

$(VAR)/icons/%.px: $(VAR)/icons/%.rec scripts/icon2px.js programs/$$*/$$*.js $(CORE)
	node scripts/icon2px.js $* $< $@

$(VAR)/icons/%.svg: $(VAR)/icons/%.px scripts/px2svg.py
	python3 scripts/px2svg.py $<

# the frames and audio stay on the VPS in v0/var/video/; only the finished video comes back
../export/%.mp4: ../video/recordings/%.rec $$(wildcard ../video/captions/$$*.csv) $(VAR)/library.json
	rsync -a --delete --exclude var/video ./ $(VPS):$(VPS_DIR)/v0/
	cd .. && rsync -aR video fonts styles.css var/v0 $(VPS):$(VPS_DIR)/
	$(call on_vps,node scripts/export.mjs $* frames && node scripts/export.mjs $* audio && node scripts/assembly.mjs $* && python3 scripts/caption.py $*)
	mkdir -p $(@D)
	scp -q $(VPS):$(VPS_DIR)/v0/var/video/$*.mp4 $@
