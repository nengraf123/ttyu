.DEFAULT_GOAL := all
.PHONY: all tg

com :=
main:
	g++ main.cc $(com)
	kitty -e --class float ./a.out

tg:
	cmake -S . -B build \
  -DCMAKE_PREFIX_PATH="$PWD/td/tdlib" \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_CXX_FLAGS="-stdlib=libc++"
	cmake --build build
	kitty -e --class float ./build/tg-client

all: main
