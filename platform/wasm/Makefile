KERNAL = ../../kernal
PROGRAMS = ../../programs

ROOT = ../..
# one build per program, each a .js and a .wasm side by side, for the playground's /play/<Name> page
OUT = $(ROOT)/PLAYGROUND/wasm
NAMES = $(notdir $(patsubst %/,%,$(wildcard $(PROGRAMS)/*/)))

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13
# this folder as the container sees it (the host's home is mounted at /host)
CONTAINER_DIR = /host$(patsubst $(HOME)%,%,$(CURDIR))

KERNAL_SRCS = $(KERNAL)/Executable.cpp $(KERNAL)/Uroboros.cpp $(KERNAL)/Phon.cpp $(KERNAL)/PhonMaster.cpp $(KERNAL)/adsr.cpp $(KERNAL)/button.cpp $(KERNAL)/input.cpp $(KERNAL)/kernal.cpp $(KERNAL)/vca.cpp $(KERNAL)/vcf.cpp $(KERNAL)/vco.cpp

INC = -I$(KERNAL) -I$(PROGRAMS) -I. -DHAS_WIRED_PADS

all: $(NAMES:%=$(OUT)/%.js)

# make fills in only the first % of a prerequisite, so the program's own files use $$*
.SECONDEXPANSION:
$(OUT)/%.js: app.cpp $(KERNAL_SRCS) $(wildcard $(KERNAL)/*.h $(PROGRAMS)/*.h) $(PROGRAMS)/$$*/$$*.cpp $(PROGRAMS)/$$*/$$*.h
	mkdir -p $(OUT)
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd $(CONTAINER_DIR) && em++ -std=c++17 app.cpp $(KERNAL_SRCS) $(PROGRAMS)/$*/$*.cpp $(INC) -I$(PROGRAMS)/$* -DPROGRAM=$* -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(OUT)/$*.js"

clean:
	rm -rf $(OUT)

.PHONY: all clean
