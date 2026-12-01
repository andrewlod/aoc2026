.PHONY: build

build:
	g++ -g -Wall lib/*.cpp day${DAY}/${NUM}.cpp -I/home/trainline/random/aoc-2026/lib -o aoc-${DAY}-${NUM}
