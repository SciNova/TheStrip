# make           ~/sdcard/StripControl-0.1.apk: sends this folder to the VPS, builds it there, copies the APK back
# make panels    res/layout/*.xml from the panel SVGs, by hand when they change
# make clean     removes build/ here and on the VPS
#
# The Android SDK is only on the VPS, so the whole build runs there as
# `make apk`, in its own copy of this folder; only the APK comes back.
# Only what changed is rebuilt, here and there.

VPS     := root@reubeninstitute.duckdns.org
VPS_DIR := /root/TheStrip-app

JAR    := /usr/local/lib/android-sdk/platforms/android-34/android.jar
KS     := key.keystore
KSPASS := android
PKG    := net.scinova.stripcontrol
APK    := build/StripControl-0.1.apk
EXPORT := ~/sdcard/StripControl-0.1.apk
PYTHON ?= python3

SOURCES := $(wildcard *.java)
RES     := $(shell find res -type f)

.PHONY: all apk clean panels

all: $(EXPORT)

# Dev-only: regenerate res/layout/*.xml + res/drawable/*.xml from TheStrip's panel SVGs.
# Not part of the build; run by hand whenever the source SVGs change.
panels:
	$(PYTHON) svg2res.py ../svg/panels/MPP-X.svg res/layout/mpp_x.xml
	$(PYTHON) svg2res.py ../svg/panels/MP-B.svg res/layout/mp_b.xml

# here: send this folder to the VPS, build it there, copy the APK back
$(EXPORT): $(SOURCES) $(RES) AndroidManifest.xml $(KS) Makefile
	rsync -a --delete --exclude build ./ $(VPS):$(VPS_DIR)/
	ssh $(VPS) "cd $(VPS_DIR) && make apk"
	rsync $(VPS):$(VPS_DIR)/$(APK) $@

# there: the real build
apk: $(APK)

$(APK): build/classes.dex build/base.apk $(KS)
	cp build/base.apk build/unaligned.apk
	cd build && aapt add -f unaligned.apk classes.dex >/dev/null
	zipalign -f 4 build/unaligned.apk build/aligned.apk
	apksigner sign --ks $(KS) --ks-pass pass:$(KSPASS) --out $@ build/aligned.apk
	rm -f build/unaligned.apk build/aligned.apk

build/res.zip: $(RES)
	mkdir -p build
	rm -f $@
	aapt2 compile --dir res -o $@

build/base.apk: build/res.zip AndroidManifest.xml
	rm -rf build/gen
	mkdir -p build/gen
	aapt2 link -I $(JAR) --manifest AndroidManifest.xml \
		--min-sdk-version 29 --target-sdk-version 34 \
		--version-code 1 --version-name 0.1 \
		--custom-package $(PKG) --java build/gen -o $@ build/res.zip

build/classes.dex: build/base.apk $(SOURCES)
	rm -rf build/classes
	mkdir -p build/classes
	javac -nowarn -Xlint:-options -source 8 -target 8 -cp $(JAR) -d build/classes \
		$(SOURCES) $$(find build/gen -name R.java)
	d8 --min-api 29 --lib $(JAR) --output build $$(find build/classes -name '*.class')

clean:
	rm -rf build
	ssh $(VPS) "rm -rf $(VPS_DIR)/build"
