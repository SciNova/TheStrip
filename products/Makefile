# make parts     parts/*.scad    -> ../var/parts/*.3mf, and their thumbnails *.png
# make products  *.scad          -> ../var/products/*.3mf
# make packages  package artwork -> ../var/packages/, plus links to the .obj/.mtl
# make all       all three
# make clean     removes all three from ../var
#
# Only what changed is rebuilt. The openscad exports run inside the
# DEBIAN-13 container, the thumbnails are rendered on the VPS (WebGL
# doesn't work in the container); everything else runs here.

SCRIPTS := ../scripts
VAR     := ../var

DEVLAB        := python3 $(HOME)/DevLab/DevLab.py DEBIAN-13 login
CONTAINER_DIR := /host$(patsubst $(HOME)%,%,$(CURDIR))
in_container   = $(DEVLAB) "cd $(CONTAINER_DIR) && $(1)"

VPS     := root@reubeninstitute.duckdns.org
VPS_DIR := /root/TheStrip-products-snapshot
on_vps   = ssh $(VPS) "cd $(VPS_DIR) && $(1)"

PARTS    := $(filter-out common,$(basename $(notdir $(wildcard parts/*.scad))))
PRODUCTS := $(filter-out common,$(basename $(wildcard *.scad)))
PACKAGES := $(basename $(notdir $(wildcard packages/*.obj)))
LINKS    := $(notdir $(wildcard packages/*.obj packages/*.mtl))
FONTS    := $(wildcard ../fonts/*)

.PHONY: all parts products packages clean

all: parts products packages

parts: $(PARTS:%=$(VAR)/parts/%.3mf) $(PARTS:%=$(VAR)/parts/%.png)

products: $(PRODUCTS:%=$(VAR)/products/%.3mf)

packages: $(PACKAGES:%=$(VAR)/packages/%-top.jpg) $(LINKS:%=$(VAR)/packages/%)

clean:
	rm -rf $(VAR)/parts $(VAR)/products $(VAR)/packages

$(VAR)/parts/%.3mf: parts/%.scad common.scad parts/parts.csv $(SCRIPTS)/scad_3mf.py
	mkdir -p $(@D)
	$(call in_container,python3 $(SCRIPTS)/scad_3mf.py $< $@)

$(VAR)/parts/%.png: $(VAR)/parts/%.3mf $(SCRIPTS)/render_png.mjs $(SCRIPTS)/render_png.html
	rsync -a $(SCRIPTS)/render_png.mjs $(SCRIPTS)/render_png.html $< $(VPS):$(VPS_DIR)/
	$(call on_vps,node render_png.mjs $(notdir $<) $(notdir $@))
	scp -q $(VPS):$(VPS_DIR)/$(notdir $@) $@

$(VAR)/products/%.3mf: %.scad common.scad $(SCRIPTS)/scad_3mf.py
	mkdir -p $(@D)
	$(call in_container,python3 $(SCRIPTS)/scad_3mf.py $< $@)

$(VAR)/packages/%-top.jpg: packages/%.obj packages/packages.csv packages/strip-package-cover.jpg $(FONTS) $(SCRIPTS)/package_art.py
	python3 $(SCRIPTS)/package_art.py $< $(@D)

$(VAR)/packages/%.obj: packages/%.obj
	mkdir -p $(@D)
	ln -sfn ../../products/packages/$*.obj $@

$(VAR)/packages/%.mtl: packages/%.mtl
	mkdir -p $(@D)
	ln -sfn ../../products/packages/$*.mtl $@
