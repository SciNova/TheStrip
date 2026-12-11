.PHONY: all debug publish clean panels

all: debug

# Dev-only: regenerate res/layout/*.xml + res/drawable/*.xml from TheStrip's panel SVGs.
# Not part of the build; run by hand whenever the source SVGs change.
panels:
	$(PYTHON) svg2res.py ../svg/panels/LRUDFF.svg res/layout/lrudff.xml
	$(PYTHON) svg2res.py ../svg/panels/ABC.svg res/layout/abc.xml
	$(PYTHON) svg2res.py ../svg/panels/ABCD.svg res/layout/abcd.xml
	$(PYTHON) svg2res.py ../svg/panels/F.svg res/layout/f.xml
	$(PYTHON) svg2res.py ../svg/panels/UD.svg res/layout/ud.xml
	$(PYTHON) svg2res.py ../svg/panels/LR.svg res/layout/lr.xml
	$(PYTHON) svg2res.py ../svg/panels/LRF.svg res/layout/lrf.xml
	$(PYTHON) svg2res.py ../svg/panels/UDF.svg res/layout/udf.xml

SDK   ?= /usr/local/lib/android-sdk
BT    ?= $(SDK)/build-tools/34.0.0
D8    ?= $(SDK)/cmdline-tools/latest/bin/d8
JAR   ?= $(SDK)/platforms/android-34/android.jar
KS    ?= $(HOME)/.android/debug.keystore
KSPASS ?= android
PUBLIC ?= /var/www/html/public/
PKG    = net.scinova.stripapp
APK    = build/StripApp-0.1.apk
PYTHON ?= python3

SOURCES := $(wildcard *.java)
RES     := $(shell find res -type f)

debug: $(APK)

# Hack: copy the built APK to the server's public folder.
publish: $(APK)
	mkdir -p $(PUBLIC)
	cp $(APK) $(PUBLIC)

$(APK): build/classes.dex build/base.apk
	cp build/base.apk build/unaligned.apk
	cd build && $(abspath $(BT))/aapt add -f unaligned.apk classes.dex >/dev/null
	$(BT)/zipalign -f 4 build/unaligned.apk build/aligned.apk
	$(BT)/apksigner sign --ks $(KS) --ks-pass pass:$(KSPASS) --out $@ build/aligned.apk
	rm -f build/unaligned.apk build/aligned.apk

build/res.zip: $(RES)
	mkdir -p build
	rm -f $@
	$(BT)/aapt2 compile --dir res -o $@

build/base.apk: build/res.zip AndroidManifest.xml
	mkdir -p build/gen
	$(BT)/aapt2 link -I $(JAR) --manifest AndroidManifest.xml \
		--min-sdk-version 29 --target-sdk-version 34 \
		--version-code 1 --version-name 0.1 \
		--custom-package $(PKG) --java build/gen -o $@ build/res.zip

build/classes.dex: build/base.apk $(SOURCES)
	rm -rf build/classes
	mkdir -p build/classes
	javac -nowarn -Xlint:-options -source 8 -target 8 -cp $(JAR) -d build/classes \
		$(SOURCES) $$(find build/gen -name R.java)
	$(D8) --min-api 29 --lib $(JAR) --output build $$(find build/classes -name '*.class')

clean:
	rm -rf build
