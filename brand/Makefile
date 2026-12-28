# make           everything below
# make favicon   ../favicon.ico, the icon at 16, 32 and 48
# make public    ../PUBLIC/logo.png, the website logo for the static site
# make app       ../app/res/mipmap-*/ic_launcher_foreground.png, the icon at Android's five densities
# make profile   ../export/profile.png, the icon for social media
#
# Only what changed is rebuilt. Everything runs here. The private site and the
# playground draw their logo with brand.py themselves.

DEPS := brand.py ../fonts/nasalization.otf
RES  := ../app/res

.PHONY: all favicon public app profile

all: favicon public app profile

favicon: ../favicon.ico

public: ../PUBLIC/logo.png

# the icon fills the inner 72 of the 108 dp an adaptive icon's foreground has
app: $(RES)/mipmap-mdpi/ic_launcher_foreground.png $(RES)/mipmap-hdpi/ic_launcher_foreground.png \
	$(RES)/mipmap-xhdpi/ic_launcher_foreground.png $(RES)/mipmap-xxhdpi/ic_launcher_foreground.png \
	$(RES)/mipmap-xxxhdpi/ic_launcher_foreground.png

profile: ../export/profile.png

../favicon.ico: $(DEPS)
	python3 brand.py icon 256 $@

../PUBLIC/logo.png: $(DEPS)
	python3 brand.py website_logo 68 $@

$(RES)/mipmap-mdpi/ic_launcher_foreground.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 72 $@

$(RES)/mipmap-hdpi/ic_launcher_foreground.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 108 $@

$(RES)/mipmap-xhdpi/ic_launcher_foreground.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 144 $@

$(RES)/mipmap-xxhdpi/ic_launcher_foreground.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 216 $@

$(RES)/mipmap-xxxhdpi/ic_launcher_foreground.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 288 $@

../export/profile.png: $(DEPS)
	mkdir -p $(@D)
	python3 brand.py icon 1024 $@
