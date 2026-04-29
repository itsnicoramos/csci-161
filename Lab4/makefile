CXX ?= c++
CXXFLAGS ?= -Wall -Wextra -pedantic -g -std=c++17

.PHONY: all clean

all: lab4x test4x

lab4x: lab4.o buglist.o
	$(CXX) $(CXXFLAGS) lab4.o buglist.o -o lab4x

lab4.o: lab4.cpp lab4.h buglist.h
	$(CXX) $(CXXFLAGS) -c lab4.cpp -o lab4.o

test4x: test4.o buglist.o
	$(CXX) $(CXXFLAGS) test4.o buglist.o -o test4x

test4.o: test4.cpp test4.h buglist.h
	$(CXX) $(CXXFLAGS) -c test4.cpp -o test4.o

buglist.o: buglist.cpp buglist.h
	$(CXX) $(CXXFLAGS) -c buglist.cpp -o buglist.o

clean:
	rm -f lab4.o buglist.o test4.o lab4x test4x
