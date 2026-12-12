.PHONY: build

build:
	g++ -g -Wall lib/*.cpp day${DAY}/${NUM}.cpp \
		-I/home/trainline/random/aoc-2026/lib \
		-I/home/trainline/random/aoc-2026/third_party/z3/include \
		-L/home/trainline/random/aoc-2026/third_party/z3/bin \
		-Wl,-rpath,/home/trainline/random/aoc-2026/third_party/z3/bin \
		-lz3 \
		-O2 \
		-o aoc-${DAY}-${NUM}
