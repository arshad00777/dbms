APP := rivasm
SRC := src/main.cpp src/assembler.cpp
BUILD_DIR := build
CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic

$(BUILD_DIR)/$(APP): $(SRC)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

.PHONY: all clean examples

all: $(BUILD_DIR)/$(APP)

clean:
	rm -rf $(BUILD_DIR)

examples: all
	@mkdir -p examples/out
	$(BUILD_DIR)/$(APP) examples/sum_n.s -o examples/out/sum_n.hex
	$(BUILD_DIR)/$(APP) examples/factorial.s -o examples/out/factorial.hex
	$(BUILD_DIR)/$(APP) examples/prime_check.s -o examples/out/prime_check.hex
	$(BUILD_DIR)/$(APP) examples/max_n.s -o examples/out/max_n.hex

