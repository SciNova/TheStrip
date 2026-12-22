BUILD = build
BUILD_CPP = $(BUILD)/cpp
SRC = src
PLATFORM = platform
INC = -I. -I$(SRC) -I$(SRC)/core -I$(SRC)/audio -I$(SRC)/hardware -I$(SRC)/graphics -DHAS_WIRED_PADS
DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

.PHONY: core library test check host wasm clean

core: $(BUILD)/core.a $(BUILD_CPP)/core.a

$(BUILD)/core.a: $(BUILD)/kernal.o $(BUILD)/application.o $(BUILD)/button.o $(BUILD)/input.o $(BUILD)/vco.o $(BUILD)/vca.o $(BUILD)/vcf.o $(BUILD)/adsr.o
	ar rcs $@ $^

$(BUILD_CPP)/core.a: $(BUILD_CPP)/kernal.o $(BUILD_CPP)/application.o $(BUILD_CPP)/button.o $(BUILD_CPP)/input.o $(BUILD_CPP)/vco.o $(BUILD_CPP)/vca.o $(BUILD_CPP)/vcf.o $(BUILD_CPP)/adsr.o
	ar rcs $@ $^

library: $(BUILD)/library.a

$(BUILD)/library.a: $(BUILD)/library.o
	ar rcs $@ $^

$(BUILD)/kernal.o: $(SRC)/core/kernal.c $(SRC)/core/kernal.h $(SRC)/core/application.h $(SRC)/core/command.h $(SRC)/hardware/input.h $(SRC)/graphics/pixel.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/core/kernal.c -o $@

$(BUILD)/application.o: $(SRC)/core/application.c $(SRC)/core/application.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/core/application.c -o $@

$(BUILD)/button.o: $(SRC)/hardware/button.c $(SRC)/hardware/button.h $(SRC)/core/kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/hardware/button.c -o $@

$(BUILD)/input.o: $(SRC)/hardware/input.c $(SRC)/hardware/input.h $(SRC)/hardware/button.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/hardware/input.c -o $@

$(BUILD)/vco.o: $(SRC)/audio/vco.c $(SRC)/audio/vco.h $(SRC)/core/config.h $(SRC)/core/kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/audio/vco.c -o $@

$(BUILD)/vca.o: $(SRC)/audio/vca.c $(SRC)/audio/vca.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/audio/vca.c -o $@

$(BUILD)/vcf.o: $(SRC)/audio/vcf.c $(SRC)/audio/vcf.h $(SRC)/core/config.h $(SRC)/audio/vco.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/audio/vcf.c -o $@

$(BUILD)/adsr.o: $(SRC)/audio/adsr.c $(SRC)/audio/adsr.h $(SRC)/core/kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -c $(SRC)/audio/adsr.c -o $@

$(BUILD)/library/CROWD_CHEERING.h $(BUILD)/library/CROWD_BOOING.h: $(SRC)/library/CROWD_CHEERING.wav $(SRC)/library/CROWD_BOOING.wav $(SRC)/library/wav2data.py
	mkdir -p $(BUILD)/library
	cd $(BUILD)/library && python3 $(CURDIR)/$(SRC)/library/wav2data.py $(CURDIR)/$(SRC)/library/CROWD_CHEERING.wav $(CURDIR)/$(SRC)/library/CROWD_BOOING.wav

$(BUILD)/library.o: $(SRC)/library/library.c $(SRC)/library/library.h $(BUILD)/library/CROWD_CHEERING.h $(BUILD)/library/CROWD_BOOING.h
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) -I$(BUILD) -c $(SRC)/library/library.c -o $@

$(BUILD_CPP)/kernal.o: $(SRC)/core/kernal.cpp $(SRC)/core/kernal.hpp $(SRC)/core/config.hpp $(SRC)/core/application.hpp $(SRC)/core/command.hpp $(SRC)/hardware/input.hpp $(SRC)/graphics/pixel.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/core/kernal.cpp -o $@

$(BUILD_CPP)/application.o: $(SRC)/core/application.cpp $(SRC)/core/application.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/core/application.cpp -o $@

$(BUILD_CPP)/button.o: $(SRC)/hardware/button.cpp $(SRC)/hardware/button.hpp $(SRC)/core/kernal.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/hardware/button.cpp -o $@

$(BUILD_CPP)/input.o: $(SRC)/hardware/input.cpp $(SRC)/hardware/input.hpp $(SRC)/hardware/button.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/hardware/input.cpp -o $@

$(BUILD_CPP)/vco.o: $(SRC)/audio/vco.cpp $(SRC)/audio/vco.hpp $(SRC)/core/config.hpp $(SRC)/core/kernal.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/audio/vco.cpp -o $@

$(BUILD_CPP)/vca.o: $(SRC)/audio/vca.cpp $(SRC)/audio/vca.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/audio/vca.cpp -o $@

$(BUILD_CPP)/vcf.o: $(SRC)/audio/vcf.cpp $(SRC)/audio/vcf.hpp $(SRC)/core/config.hpp $(SRC)/audio/vco.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/audio/vcf.cpp -o $@

$(BUILD_CPP)/adsr.o: $(SRC)/audio/adsr.cpp $(SRC)/audio/adsr.hpp $(SRC)/core/kernal.hpp
	mkdir -p $(BUILD_CPP)
	g++ -std=c++17 -Wall -Wextra $(INC) -c $(SRC)/audio/adsr.cpp -o $@

test: $(BUILD)/vco-test $(BUILD)/kernal-test-clock $(BUILD)/kernal-test-state $(BUILD)/sd-test
	$(BUILD)/vco-test
	$(BUILD)/kernal-test-clock
	$(BUILD)/kernal-test-state
	$(BUILD)/sd-test

check: $(BUILD)/vco-check
	$(BUILD)/vco-check

$(BUILD)/vco-test: test/vco-test.c $(BUILD)/core.a
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) test/vco-test.c $(BUILD)/core.a -lm -o $@

$(BUILD)/vco-check: test/vco-check.c $(BUILD)/core.a
	mkdir -p $(BUILD)
	gcc -O3 -Wall -Wextra $(INC) test/vco-check.c $(BUILD)/core.a -lm -o $@

$(BUILD)/kernal-test-clock: test/kernal-test-clock.c $(BUILD)/core.a
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) test/kernal-test-clock.c $(BUILD)/core.a -lm -o $@

$(BUILD)/kernal-test-state: test/kernal-test-state.c $(BUILD)/core.a
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) test/kernal-test-state.c $(BUILD)/core.a -lm -o $@

$(BUILD)/sd-test: test/sd-test.c $(SRC)/hardware/sd.h $(PLATFORM)/host/sd.c
	mkdir -p $(BUILD)
	gcc -Wall -Wextra $(INC) test/sd-test.c $(PLATFORM)/host/sd.c -o $@

host: $(BUILD)/host/app $(BUILD)/host/cpp/app

$(BUILD)/host/app: $(PLATFORM)/host/app.c $(BUILD)/core.a $(BUILD)/library.a
	mkdir -p $(BUILD)/host
	gcc -Wall -Wextra $(INC) $(PLATFORM)/host/app.c $(BUILD)/core.a $(BUILD)/library.a -lm -o $@

$(BUILD)/host/cpp/app: $(PLATFORM)/host/app.cpp $(BUILD_CPP)/core.a $(BUILD)/library.a
	mkdir -p $(BUILD)/host/cpp
	g++ -std=c++17 -Wall -Wextra $(INC) $(PLATFORM)/host/app.cpp $(BUILD_CPP)/core.a $(BUILD)/library.a -lm -o $@

wasm: $(BUILD)/wasm/app.js $(BUILD)/wasm/cpp/app.js

$(BUILD)/wasm/app.js: $(PLATFORM)/wasm/app.c $(SRC)/core/kernal.c $(SRC)/core/application.c $(SRC)/hardware/input.c $(SRC)/audio/vco.c $(SRC)/audio/vca.c $(SRC)/audio/vcf.c $(SRC)/audio/adsr.c $(SRC)/library/library.c $(SRC)/core/kernal.h $(SRC)/core/application.h $(SRC)/core/command.h $(SRC)/core/config.h $(SRC)/hardware/input.h $(SRC)/graphics/pixel.h $(SRC)/library/library.h $(BUILD)/library/CROWD_CHEERING.h $(BUILD)/library/CROWD_BOOING.h
	mkdir -p $(BUILD)/wasm
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/NEW && emcc $(PLATFORM)/wasm/app.c $(SRC)/core/kernal.c $(SRC)/core/application.c $(SRC)/hardware/input.c $(SRC)/audio/vco.c $(SRC)/audio/vca.c $(SRC)/audio/vcf.c $(SRC)/audio/adsr.c $(SRC)/library/library.c $(INC) -I$(BUILD) -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(BUILD)/wasm/app.js"

$(BUILD)/wasm/cpp/app.js: $(PLATFORM)/wasm/app.cpp $(SRC)/core/kernal.cpp $(SRC)/core/application.cpp $(SRC)/hardware/input.cpp $(SRC)/audio/vco.cpp $(SRC)/audio/vca.cpp $(SRC)/audio/vcf.cpp $(SRC)/audio/adsr.cpp $(SRC)/library/library.c $(SRC)/core/kernal.hpp $(SRC)/core/application.hpp $(SRC)/core/command.hpp $(SRC)/core/config.hpp $(SRC)/hardware/input.hpp $(SRC)/graphics/pixel.hpp $(SRC)/library/library.h $(BUILD)/library/CROWD_CHEERING.h $(BUILD)/library/CROWD_BOOING.h
	mkdir -p $(BUILD)/wasm/cpp
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/NEW && emcc $(SRC)/library/library.c $(INC) -I$(BUILD) -c -o $(BUILD)/wasm/cpp/library.o && em++ -std=c++17 $(PLATFORM)/wasm/app.cpp $(SRC)/core/kernal.cpp $(SRC)/core/application.cpp $(SRC)/hardware/input.cpp $(SRC)/audio/vco.cpp $(SRC)/audio/vca.cpp $(SRC)/audio/vcf.cpp $(SRC)/audio/adsr.cpp $(BUILD)/wasm/cpp/library.o $(INC) -I$(BUILD) -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(BUILD)/wasm/cpp/app.js"

clean:
	rm -rf $(BUILD)
