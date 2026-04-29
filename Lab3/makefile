CXX ?= g++
CXXFLAGS ?= -Wall -Wextra -pedantic -std=c++17 -g

all: lab3x test3x

lab3x: lab3.o ranking.o
	$(CXX) $(CXXFLAGS) lab3.o ranking.o -o lab3x

test3x: test3.o ranking.o
	$(CXX) $(CXXFLAGS) test3.o ranking.o -o test3x

lab3.o: lab3.cpp lab3.h ranking.h
	$(CXX) $(CXXFLAGS) -c lab3.cpp -o lab3.o

test3.o: test3.cpp test3.h ranking.h
	$(CXX) $(CXXFLAGS) -c test3.cpp -o test3.o

ranking.o: ranking.cpp ranking.h
	$(CXX) $(CXXFLAGS) -c ranking.cpp -o ranking.o

clean:
	rm -f lab3.o test3.o ranking.o lab3x test3x

.PHONY: all clean
