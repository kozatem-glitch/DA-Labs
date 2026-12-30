CC      = gcc
CXX     = g++
CFLAGS  = -std=c11 -O2 -Wall -Wextra -Werror
CXXFLAGS= -std=c++20 -O2 -Wall -Wextra -Werror

all: lab1 benchmark

lab1: lab1.c
	$(CC) $(CFLAGS) lab1.c -o lab1

benchmark: benchmark.cpp lab1.c
	$(CXX) $(CXXFLAGS) benchmark.cpp -o benchmark

clean:
	rm -f lab1 benchmark