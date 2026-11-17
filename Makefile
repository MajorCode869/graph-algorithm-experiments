CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SOURCES = $(wildcard src/*.cpp)
PROGRAMS = $(patsubst src/%.cpp,build/%,$(SOURCES))

.PHONY: all test clean
all: $(PROGRAMS)

build/%: src/%.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	python3 tests/test_experiments.py

clean:
	rm -rf build
