CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude
SRC = src/main.cpp src/engine.cpp src/algorithms.cpp

all: CyberLogEngine
CyberLogEngine: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o CyberLogEngine
CyberLogTests: tests/test_main.cpp src/engine.cpp src/algorithms.cpp
	$(CXX) $(CXXFLAGS) $^ -o CyberLogTests
test: CyberLogTests
	./CyberLogTests
clean:
	rm -f CyberLogEngine CyberLogTests
.PHONY: all test clean
