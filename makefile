.PHONY: build run

build:
	mkdir -p build
	clang++ src/main.cpp src/window/window.cpp src/render/render.cpp -o build/main -g -std=c++23 -Wall -Wextra -Wswitch-default -lglfw3 -lvulkan-1 -Isrc # Headers trip these: -Wfloat-equal -Wswitch-enum

run: build
	build/main
