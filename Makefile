.DEFAULT_GOAL := all
.PHONY: all tg

com :=  -Oz -flto -ffunction-sections -fdata-sections -fvisibility=hidden -s -Wl,--gc-sections -Wl,--as-needed -Wl,--build-id=none
cc := cc/main.cc cc/moe.cc cc/loop.cc
main:
	clang++ $(cc) $(com) -o a.out
	kitty -e --class float ./a.out

tg:
	cmake -S . -B build \
  -DCMAKE_PREFIX_PATH="$PWD/td/tdlib" \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_CXX_FLAGS="-stdlib=libc++"
	cmake --build build
	kitty -e --class float ./build/tg-client

all: main
