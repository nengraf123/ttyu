com:= -lcurl -pthread

all:
	g++ main.cc $(com)
	kitty -e --class float ./a.out
