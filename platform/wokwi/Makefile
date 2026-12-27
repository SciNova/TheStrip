ROOT = ../..
KERNAL = $(ROOT)/kernal
PROGRAMS = $(ROOT)/programs
MERGE = merge.py

SDCARD = $(HOME)/sdcard

INC = \
	-I$(KERNAL) \
	-I$(PROGRAMS) \
	-I$(PROGRAMS)/MoodLight \
	-DHAS_WIRED_PADS

SRCS = \
	$(KERNAL)/Executable.cpp \
	$(KERNAL)/Uroboros.cpp \
	$(KERNAL)/Phon.cpp \
	$(KERNAL)/PhonMaster.cpp \
	$(KERNAL)/adsr.cpp \
	$(KERNAL)/button.cpp \
	$(KERNAL)/input.cpp \
	$(KERNAL)/kernal.cpp \
	$(KERNAL)/vca.cpp \
	$(KERNAL)/vcf.cpp \
	$(KERNAL)/vco.cpp \
	$(PROGRAMS)/MoodLight/MoodLight.cpp \
	app.cpp

HDRS = \
	$(KERNAL)/config.h \
	$(KERNAL)/adsr.h \
	$(KERNAL)/Uroboros.h \
	$(KERNAL)/Phon.h \
	$(KERNAL)/PhonMaster.h \
	$(KERNAL)/button.h \
	$(PROGRAMS)/Command.h \
	$(KERNAL)/input.h \
	$(KERNAL)/kernal.h \
	$(KERNAL)/vca.h \
	$(KERNAL)/vcf.h \
	$(KERNAL)/vco.h \
	$(PROGRAMS)/Program.h \
	$(PROGRAMS)/Bleep.h \
	$(PROGRAMS)/Blop.h \
	$(KERNAL)/Executable.h \
	$(PROGRAMS)/MoodLight/MoodLight.h

all: $(SDCARD)/app.cpp

$(SDCARD)/app.cpp: $(MERGE) $(SRCS) $(HDRS)
	python3 $(MERGE) $(INC) -o $(SDCARD)/app.cpp $(SRCS)

clean:
	rm -f $(SDCARD)/app.cpp

.PHONY: all clean
